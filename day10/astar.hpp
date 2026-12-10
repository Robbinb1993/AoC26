#pragma once

#include <functional>
#include <queue>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

template <class State, class Hash = std::hash<State>>
class AStar {
private:
    using MoveCount = std::function<int(const State &)>;
    using NextState = std::function<State(const State &, int)>;
    using IsGoal = std::function<bool(const State &)>;
    using Heuristic = std::function<int(const State &)>;

    MoveCount moveCount;
    NextState nextState;
    IsGoal isGoal;
    Heuristic heuristic;
    Hash hash;

public:
    AStar(MoveCount countMoves, NextState makeNextState, IsGoal goalTest,
            Heuristic estimate, Hash stateHash = {})
        : moveCount(std::move(countMoves)), nextState(std::move(makeNextState)),
          isGoal(std::move(goalTest)), heuristic(std::move(estimate)), hash(std::move(stateHash)) {}

    int solve(const State &initial) const {
        // Order by f, then prefer larger g.
        using Node = std::tuple<int, int, State>;
        std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;
        std::unordered_map<State, int, Hash> dist(0, hash);
        dist.emplace(initial, 0);
        pq.emplace(heuristic(initial), 0, initial);

        while (!pq.empty()) {
            auto [f, negSteps, curr] = pq.top();
            pq.pop();
            const int steps = -negSteps;

            if (steps > dist.at(curr))
                continue;

            if (isGoal(curr))
                return steps;

            for (int move = 0; move < moveCount(curr); ++move) {
                State next = nextState(curr, move);
                const int nextSteps = steps + 1;
                auto [it, inserted] = dist.try_emplace(next, nextSteps);
                if (!inserted) {
                    if (nextSteps >= it->second)
                        continue;
                    it->second = nextSteps;
                }

                const int h = heuristic(next);
                pq.emplace(nextSteps + h, -nextSteps, std::move(next));
            }
        }

        return -1;
    }
};
