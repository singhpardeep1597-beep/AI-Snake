#include "Pathfinding.h"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>

using namespace snake;

int expectedCost(const Board& board, int from, int to, const std::vector<int>& body) {
    constexpr int Unknown = 100000;
    Board costs;
    costs.fill(Unknown);
    costs[from] = 0;
    for (int pass = 0; pass < Count - 1; ++pass) {
        for (int i = 0; i < Count; ++i) {
            if (i != from && std::find(body.begin(), body.end(), i) != body.end()) continue;
            for (int j = 0; j < Count; ++j) {
                if (i == j || distance(i,j) != 1) continue;
                if (j != from && std::find(body.begin(), body.end(), j) != body.end()) continue;
                costs[j] = std::min(costs[j], costs[i] + board[j]);
            }
        }
    }
    return costs[to] == Unknown ? -1 : costs[to];
}

void check(const Board& board, int from, int to, const std::vector<int>& body) {
    const int want = expectedCost(board, from, to, body);
    for (auto alg : {Algorithm::Dijkstra, Algorithm::AStar}) {
        const auto result = findPath(board, from, to, body, alg);
        assert(result.cost == want);
        if (want == -1) {
            assert(result.path.empty());
            continue;
        }
        assert(result.path.front() == from && result.path.back() == to);
        int cost = 0;
        for (size_t i = 1; i < result.path.size(); ++i) {
            assert(distance(result.path[i-1], result.path[i]) == 1);
            assert(std::find(body.begin(), body.end(), result.path[i]) == body.end());
            cost += board[result.path[i]];
        }
        assert(cost == result.cost);
    }
}

int main() {
    const auto hot = weights({Zone{cell(5,4),2},Zone{cell(7,6),3},Zone{cell(9,0),2}});
    assert(hot[cell(5,4)] == 4);
    assert(hot[cell(5,2)] == 2);
    assert(hot[cell(0,0)] == 1);
    auto flat = hot;
    flat.fill(1);
    const int start = cell(2,4), goal = cell(10,4);
    const std::vector<int> initial{start, cell(1,4), cell(0,4)};
    auto plain = findPath(flat, start, goal, initial, Algorithm::AStar);
    auto weighted = findPath(hot, start, goal, initial, Algorithm::AStar);
    assert(plain.cost == 8 && weighted.path != plain.path);
    check(hot, start, goal, initial);
    check(flat, 0, 0, {0});
    check(flat, 0, Count-1, {0, 1, Columns});
    check(flat, 0, 1, {0, 1});
    assert(findPath(flat, -1, 0, {}, Algorithm::AStar).path.empty());
    std::mt19937 random(230);
    for (int trial = 0; trial < 80; ++trial) {
        Zones zones{};
        for (auto& zone : zones) zone = {int(random() % Count), 2 + int(random() % 4)};
        const int from = random() % Count, to = random() % Count;
        std::vector<int> body{from};
        for (int i = 0; i < 9; ++i) body.push_back(random() % Count);
        check(weights(zones), from, to, body);
    }
    std::cout << "Passed 80 randomized boards and all targeted checks.\n";
}
