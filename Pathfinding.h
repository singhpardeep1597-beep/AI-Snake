#pragma once
#include <array>
#include <vector>

namespace snake {
constexpr int Columns = 11;
constexpr int Rows = 8;
constexpr int Count = Columns * Rows;
using Board = std::array<int, Count>;
constexpr int cell(int x, int y) { return y * Columns + x; }

struct Zone { int center; int radius; };
using Zones = std::array<Zone, 3>;

enum class Algorithm { Dijkstra, AStar };
struct Search {
    std::vector<int> visited;
    std::vector<int> path;
    int cost = -1;
};

int distance(int a, int b);
Board weights(const Zones& zones);
Search findPath(const Board& board, int head, int fruit,
                const std::vector<int>& body, Algorithm algorithm);
}
