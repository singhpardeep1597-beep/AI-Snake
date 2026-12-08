#include "Pathfinding.h"
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <queue>

namespace snake {
int distance(int a, int b) {
    return std::abs(a % Columns - b % Columns) +
           std::abs(a / Columns - b / Columns);
}

int estimateDistance(Algorithm algorithm, int position, int fruit) {
    if (algorithm == Algorithm::Dijkstra) return 0;
    return distance(position, fruit);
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
    struct QueueEntry {
        int cellIndex;
        int priority;
        int remainingEstimate;
    };
    struct LowestCostFirst {
        bool operator()(const QueueEntry& a, const QueueEntry& b) const {
            if (a.priority != b.priority)
                return a.priority > b.priority;
            if (a.remainingEstimate != b.remainingEstimate)
                return a.remainingEstimate > b.remainingEstimate;
            return a.cellIndex > b.cellIndex;
        }
    };
    std::priority_queue<QueueEntry, std::vector<QueueEntry>, LowestCostFirst> open;
    gCost[head] = 0;
    const int startEstimate = estimateDistance(algorithm, head, fruit);
    open.push({head, startEstimate, startEstimate});
    constexpr int dx[] = {0, 1, 0, -1};
    constexpr int dy[] = {-1, 0, 1, 0};
    while (!open.empty()) {
        const QueueEntry entry = open.top();
        open.pop();
        const int current = entry.cellIndex;
        if (settled[current] || entry.priority != gCost[current] + entry.remainingEstimate)
            continue;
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
            const int estimate = estimateDistance(algorithm, next, fruit);
            open.push({next, candidate + estimate, estimate});
        }
    }
    return result;
}
}
