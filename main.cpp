#include "Pathfinding.h"
#include "raylib.h"
#include <algorithm>

using namespace snake;

constexpr int Tile = 56;
constexpr int Left = 30;
constexpr int Top = 116;
constexpr Color Background{14, 21, 29, 255};
constexpr Color Panel{24, 34, 44, 255};
constexpr Color Ink{232, 239, 235, 255};
constexpr Color Muted{165, 186, 189, 255};
constexpr Color Mint{109, 233, 182, 255};
constexpr Color Gold{255, 205, 111, 255};
constexpr Color Coral{252, 120, 108, 255};
constexpr Color Heat[] = {{0,0,0,0},{35,51,60,255},{63,65,55,255},
    {89,71,54,255},{113,72,53,255},{135,72,52,255},
    {154,66,55,255},{172,59,58,255}};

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
    DrawRectangleRounded(box, .27f, 8, hovered ? color : Panel);
    DrawRectangleLines(int(box.x), int(box.y), int(box.width),
                       int(box.height), color);
    DrawText(label, 702, y + 12, 20, hovered ? Background : color);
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
        DrawText("AI SNAKE", Left, 24, 39, Ink);
        DrawText("Weighted pathfinding  /  VGP230", Left + 2, 73, 20, Muted);
        for (int i = 0; i < Count; ++i) {
            Vector2 c = center(i);
            int x = int(c.x) - Tile / 2, y = int(c.y) - Tile / 2;
            DrawRectangle(x + 2, y + 2, Tile - 4, Tile - 4, Heat[game.board[i]]);
            DrawText(TextFormat("%d", game.board[i]), x + 7, y + 6, 15, Ink);
        }
        for (const auto& zone : Maps[game.map]) {
            Vector2 c = center(zone.center);
            DrawCircleLines(int(c.x), int(c.y), 19, Gold);
        }
        for (int i = 0; i < game.checked; ++i) {
            Vector2 c = center(game.result.visited[i]);
            DrawCircleV({c.x + 14, c.y + 14}, 3.5f, SKYBLUE);
        }
        for (int i = 1; i < game.revealed; ++i)
            DrawLineEx(center(game.result.path[i-1]), center(game.result.path[i]), 5, Gold);
        if (game.body.front() != game.fruit) {
            Vector2 c = center(game.fruit);
            DrawCircleV(c, 13, Coral);
            DrawCircleV({c.x - 4, c.y - 5}, 4, GOLD);
        }
        for (int i = int(game.body.size()) - 1; i >= 0; --i) {
            Vector2 c = center(game.body[i]);
            DrawRectangleRounded({c.x - 17, c.y - 17, 34, 34}, .4f, 6,
                                 i == 0 ? Mint : Color{55,158,116,255});
            if (i == 0) {
                DrawCircleV({c.x - 5, c.y - 3}, 2.5f, Background);
                DrawCircleV({c.x + 5, c.y - 3}, 2.5f, Background);
            }
        }

        DrawText("COMPARE ON ONE BOARD", 686, 116, 16, Muted);
        if (button(147, "D  /  Dijkstra", Mint)) game.StartSearch(Algorithm::Dijkstra);
        if (button(202, "A  /  A*", Gold)) game.StartSearch(Algorithm::AStar);
        if (button(275, "R  /  Reset snake", Muted)) game.Reset();
        if (button(330, "N  /  Next board", Muted)) game.NextBoard();
        DrawText(TextFormat("Board %d   |   3 peak cells", game.map + 1), 686, 402, 17, Ink);
        DrawText(game.status, 686, 435, 20, Mint);
        if (game.checked > 0) {
            DrawText(game.selected == Algorithm::Dijkstra ? "Dijkstra: gCost" : "A*: gCost + hCost",
                     686, 469, 18, Ink);
            DrawText(TextFormat("Cells visited: %d", game.checked), 686, 498, 18, Ink);
            if (game.revealed > 0 && game.result.cost >= 0)
                DrawText(TextFormat("Route cost: %d", game.result.cost), 686, 525, 18, Ink);
        }
        DrawText("Click a cell to move the fruit. Numbers are entry costs; rings mark peaks.",
                 Left, 580, 17, Muted);
        DrawText("Blue dots = visited cells    Gold line = cheapest route", Left, 606, 16, Muted);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
