#include "Pathfinding.h"
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <queue>
#include <tuple>

namespace snake {
int distance(int a, int b) {
    return std::abs(a % Columns - b % Columns) +
           std::abs(a / Columns - b / Columns);
}

Board weights(const Zones& zones) {
    Board board;
    board.fill(1);
    for (const auto& zone : zones) {
        const int radius = std::clamp(zone.radius, 2, 5);
        for (int i = 0; i < Count; ++i) {
            const int steps = distance(i, zone.center);
            if (steps <= radius)
                board[i] = std::max(board[i], 2 + radius - steps);
        }
    }
    return board;
}

Search findPath(const Board& board, int head, int fruit,
                const std::vector<int>& body, Algorithm algorithm) {
    Search result;
    if (head < 0 || head >= Count || fruit < 0 || fruit >= Count)
        return result;
    std::array<bool, Count> blocked{};
    std::array<bool, Count> settled{};
    for (int i : body)
        if (i >= 0 && i < Count && i != head) blocked[i] = true;
    if (blocked[fruit]) return result;

    Board gCost, parent;
    gCost.fill(std::numeric_limits<int>::max());
    parent.fill(-1);
    auto hCost = [&](int i) {
        return algorithm == Algorithm::AStar ? distance(i, fruit) : 0;
    };

    using Entry = std::tuple<int, int, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;
    gCost[head] = 0;
    open.emplace(hCost(head), hCost(head), head);
    constexpr int dx[] = {0, 1, 0, -1};
    constexpr int dy[] = {-1, 0, 1, 0};
    while (!open.empty()) {
        const auto [priority, remaining, current] = open.top();
        open.pop();
        if (settled[current] || priority != gCost[current] + remaining) continue;
        settled[current] = true;
        result.visited.push_back(current);
        if (current == fruit) {
            result.cost = gCost[current];
            for (int p = current; p != -1; p = parent[p])
                result.path.push_back(p);
            std::reverse(result.path.begin(), result.path.end());
            return result;
        }
        for (int d = 0; d < 4; ++d) {
            int x = current % Columns + dx[d];
            int y = current / Columns + dy[d];
            if (x < 0 || y < 0 || x >= Columns || y >= Rows) continue;
            const int next = cell(x, y);
            if (blocked[next] || settled[next]) continue;
            const int candidate = gCost[current] + board[next];
            if (candidate >= gCost[next]) continue;
            gCost[next] = candidate;
            parent[next] = current;
            const int estimate = hCost(next);
            open.emplace(candidate + estimate, estimate, next);
        }
    }
    return result;
}
}
