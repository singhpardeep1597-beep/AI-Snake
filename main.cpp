#include "Pathfinding.h"
#include "raylib.h"
#include <algorithm>

using namespace snake;

constexpr int Tile = 56;
constexpr int Left = 30;
constexpr int Top = 116;
constexpr Color Background{247, 247, 240, 255};
constexpr Color Panel{255, 255, 251, 255};
constexpr Color Ink{28, 43, 40, 255};
constexpr Color Muted{74, 90, 86, 255};
constexpr Color Green{22, 113, 78, 255};
constexpr Color Blue{33, 89, 158, 255};
constexpr Color Peak{155, 66, 28, 255};
constexpr Color FruitColor{185, 48, 58, 255};
constexpr Color Heat[] = {{0,0,0,0},{228,235,228,255},{250,234,204,255},
    {249,221,181,255},{249,205,158,255},{245,187,135,255},
    {241,165,109,255},{235,149,91,255}};

const std::vector<int> StartBody{cell(2,4),cell(1,4),cell(0,4)};
const Zones Maps[] = {
    {Zone{cell(5,4),2}, Zone{cell(7,6),3}, Zone{cell(9,0),2}},
    {Zone{cell(3,2),4}, Zone{cell(8,3),2}, Zone{cell(6,7),3}},
    {Zone{cell(4,5),5}, Zone{cell(8,1),2}, Zone{cell(2,0),2}}
};

Vector2 center(int i) {
    return {float(Left + i % Columns * Tile + Tile / 2),
            float(Top + i / Columns * Tile + Tile / 2)};
}

bool button(int y, const char* label, Color color) {
    Rectangle box{686, float(y), 238, 44};
    const bool hovered = CheckCollisionPointRec(GetMousePosition(), box);
    DrawRectangleRec(box, hovered ? color : Panel);
    DrawRectangleLines(int(box.x), int(box.y), int(box.width),
                       int(box.height), color);
    DrawText(label, 702, y + 12, 20, hovered ? WHITE : color);
    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

struct Game {
    int map = 0;
    int fruit = cell(10, 4);
    Board board = weights(Maps[0]);
    std::vector<int> body = StartBody;
    Search result;
    Algorithm selected = Algorithm::Dijkstra;
    int checked = 0;
    int revealed = 0;
    int moved = 0;
    float timer = 0;
    bool started = false;
    const char* status = "Pick an algorithm";

    void Reset() {
        body = StartBody;
        result = {};
        started = false;
        checked = 0;
        revealed = 0;
        moved = 0;
        timer = 0;
        status = "Pick an algorithm";
    }

    void StartSearch(Algorithm method) {
        Reset();
        selected = method;
        result = findPath(board, body.front(), fruit, body, selected);
        started = true;
        status = "Searching...";
    }

    void NextBoard() {
        map = (map + 1) % 3;
        board = weights(Maps[map]);
        Reset();
    }

    void UpdateAnimation(float seconds) {
        if (!started) return;

        timer += std::min(seconds, 0.1f);
        if (checked < int(result.visited.size())) {
            if (timer >= 0.022f) {
                ++checked;
                timer = 0;
            }
            return;
        }
        if (result.path.empty()) {
            started = false;
            status = "No route to the fruit";
            return;
        }
        if (revealed < int(result.path.size())) {
            status = "Drawing the route...";
            if (timer >= 0.062f) {
                ++revealed;
                timer = 0;
            }
            return;
        }
        if (moved + 1 < int(result.path.size())) {
            status = "Following the route...";
            if (timer >= 0.135f) {
                ++moved;
                timer = 0;
                body.insert(body.begin(), result.path[moved]);
                if (body.front() != fruit) body.pop_back();
            }
            return;
        }
        started = false;
        status = "Fruit reached!";
    }
};

int main() {
    InitWindow(954, 636, "AI Snake | VGP230");
    SetTargetFPS(60);
    Game game;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_D)) game.StartSearch(Algorithm::Dijkstra);
        if (IsKeyPressed(KEY_A)) game.StartSearch(Algorithm::AStar);
        if (IsKeyPressed(KEY_R)) game.Reset();
        if (IsKeyPressed(KEY_N)) game.NextBoard();
        const Vector2 mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            mouse.x >= Left && mouse.x < Left + Columns * Tile &&
            mouse.y >= Top && mouse.y < Top + Rows * Tile) {
            const int target = cell(int(mouse.x - Left) / Tile, int(mouse.y - Top) / Tile);
            if (std::find(StartBody.begin(), StartBody.end(), target) == StartBody.end()) {
                game.fruit = target;
                game.Reset();
            }
        }

        game.UpdateAnimation(GetFrameTime());

        BeginDrawing();
        ClearBackground(Background);
        DrawText("AI Snake", Left, 25, 40, Ink);
        DrawText("Find the lowest-cost route to the fruit.", Left, 76, 19, Muted);
        for (int i = 0; i < Count; ++i) {
            Vector2 c = center(i);
            int x = int(c.x) - Tile / 2, y = int(c.y) - Tile / 2;
            DrawRectangle(x + 2, y + 2, Tile - 4, Tile - 4, Heat[game.board[i]]);
            DrawText(TextFormat("%d", game.board[i]), x + 7, y + 6, 15, Ink);
        }
        for (const auto& zone : Maps[game.map]) {
            Vector2 c = center(zone.center);
            DrawCircleLines(int(c.x), int(c.y), 19, Peak);
        }
        for (int i = 0; i < game.checked; ++i) {
            Vector2 c = center(game.result.visited[i]);
            DrawCircleV({c.x + 14, c.y + 14}, 3.5f, Blue);
        }
        for (int i = 1; i < game.revealed; ++i)
            DrawLineEx(center(game.result.path[i-1]), center(game.result.path[i]), 4, Blue);
        if (game.body.front() != game.fruit) {
            Vector2 c = center(game.fruit);
            DrawCircleV(c, 13, FruitColor);
            DrawCircleV({c.x - 4, c.y - 5}, 3, WHITE);
        }
        for (int i = int(game.body.size()) - 1; i >= 0; --i) {
            Vector2 c = center(game.body[i]);
            DrawRectangle(int(c.x) - 17, int(c.y) - 17, 34, 34,
                          i == 0 ? Green : Color{90, 151, 113, 255});
            if (i == 0) {
                DrawCircleV({c.x - 5, c.y - 3}, 2.5f, Background);
                DrawCircleV({c.x + 5, c.y - 3}, 2.5f, Background);
            }
        }

        DrawRectangle(673, 111, 265, 455, Panel);
        DrawText("Choose an algorithm", 686, 120, 18, Ink);
        if (button(147, "Dijkstra (D)", Green)) game.StartSearch(Algorithm::Dijkstra);
        if (button(202, "A* (A)", Blue)) game.StartSearch(Algorithm::AStar);
        if (button(275, "Reset (R)", Muted)) game.Reset();
        if (button(330, "Next board (N)", Muted)) game.NextBoard();
        DrawText(TextFormat("Board %d   /   3 peaks", game.map + 1), 686, 402, 17, Ink);
        DrawText(game.status, 686, 435, 19, Green);
        if (game.checked > 0) {
            DrawText(game.selected == Algorithm::Dijkstra ? "Dijkstra: gCost" : "A*: gCost + hCost",
                     686, 469, 18, Ink);
            DrawText(TextFormat("Cells visited: %d", game.checked), 686, 498, 18, Ink);
            if (game.revealed > 0 && game.result.cost >= 0)
                DrawText(TextFormat("Route cost: %d", game.result.cost), 686, 525, 18, Ink);
        }
        DrawText("Click a tile to move the fruit. Tile numbers show the cost to enter.",
                 Left, 580, 17, Muted);
        DrawText("Warm tiles: hot zones    Blue dots: searched    Blue line: route", Left, 606, 16, Muted);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
