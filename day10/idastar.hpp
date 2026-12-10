#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <unordered_map>
#include <utility>
#include <vector>

template <class State, class Hash = std::hash<State>>
class IDAStar {
private:
    static constexpr int INF = std::numeric_limits<int>::max();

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
    IDAStar(MoveCount countMoves, NextState makeNextState, IsGoal goalTest,
            Heuristic estimate, Hash stateHash = {})
        : moveCount(std::move(countMoves)), nextState(std::move(makeNextState)),
          isGoal(std::move(goalTest)), heuristic(std::move(estimate)), hash(std::move(stateHash)) {}

    int solve(const State &initial) const {
        if (isGoal(initial))
            return 0;

        struct Frame {
            State state;
            int nextMove = 0;
        };

        std::vector<Frame> stack;
        std::unordered_map<State, int, Hash> bestDepth(0, hash);
        int bound = heuristic(initial);

        while (true) {
            int nextBound = INF;
            stack.reserve((std::size_t)bound + 1);
            stack.push_back({initial});
            bestDepth.clear();
            bestDepth.emplace(initial, 0);

            while (!stack.empty()) {
                Frame &frame = stack.back();
                if (frame.nextMove == moveCount(frame.state)) {
                    stack.pop_back();
                    continue;
                }

                const int move = frame.nextMove++;
                State next = nextState(frame.state, move);
                const int g = (int)stack.size();
                const auto previous = bestDepth.find(next);
                if (previous != bestDepth.end() && previous->second <= g)
                    continue;

                const int f = g + heuristic(next);
                if (f > bound) {
                    nextBound = std::min(nextBound, f);
                    continue;
                }

                if (isGoal(next))
                    return g;

                if (previous == bestDepth.end())
                    bestDepth.emplace(next, g);
                else
                    previous->second = g;
                stack.push_back({std::move(next)});
            }

            if (nextBound == INF)
                return -1;

            bound = nextBound;
        }
    }
};
