#include <bits/stdc++.h>

#include "astar.hpp"
#include "idastar.hpp"

using namespace std;

using Grid = vector<string>;
using State = vector<pair<int, int>>;

constexpr int DX[4] = {-1, 0, 1, 0};
constexpr int DY[4] = {0, 1, 0, -1};

bool isOpen(const Grid &grid, const int x, const int y) {
    if (x < 0 || y < 0)
        return false;

    const size_t row = (size_t)x, col = (size_t)y;
    return row < grid.size() && col < grid[row].size() && grid[row][col] != '#';
}

struct StateHash {
    size_t operator()(const State &state) const noexcept {
        size_t h = 0;

        for (const auto &[x, y] : state) {
            const size_t v = (uint64_t(x) << 32) | uint32_t(y);

            h ^= v + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        }

        return h;
    }
};

vector<vector<int>> calculateDistances(const Grid &grid) {
    const size_t N = grid.size();
    const size_t M = grid.front().size();
    vector<vector<int>> dist(N, vector<int>(M, -1));
    queue<pair<int, int>> Q;

    for (size_t i = 0; i < N; i++) {
        for (size_t j = 0; j < M; j++) {
            if (grid[i][j] == 'S') {
                dist[i][j] = 0;
                Q.emplace((int)i, (int)j);
            }
        }
    }

    while (!Q.empty()) {
        const auto [x, y] = Q.front();
        Q.pop();
        const int nextDistance = dist[(size_t)x][(size_t)y] + 1;

        for (int d = 0; d < 4; d++) {
            const int nx = x + DX[d];
            const int ny = y + DY[d];

            if (!isOpen(grid, nx, ny))
                continue;

            int &distance = dist[(size_t)nx][(size_t)ny];
            if (distance == -1) {
                distance = nextDistance;
                Q.emplace(nx, ny);
            }
        }
    }

    return dist;
}

int solve(const Grid &grid) {
    const size_t N = grid.size();
    const size_t M = grid.front().size();
    State initial;
    vector<vector<bool>> shelters(N, vector<bool>(M, false));

    for (size_t i = 0; i < N; i++) {
        for (size_t j = 0; j < M; j++) {
            if (grid[i][j] == '@')
                initial.emplace_back((int)i, (int)j);
            else if (grid[i][j] == 'S')
                shelters[i][j] = true;
        }
    }

    const auto shelterDist = calculateDistances(grid);
    const bool reachable = all_of(initial.begin(), initial.end(), [&](const auto &position) {
        const auto [x, y] = position;
        return shelterDist[(size_t)x][(size_t)y] != -1;
    });

    auto moveCount = [](const State &) { return 4; };
    auto nextState = [&](const State &state, int direction) {
        State next = state;
        for (auto &[x, y] : next) {
            int nx = x + DX[direction];
            int ny = y + DY[direction];
            if (isOpen(grid, nx, ny)) {
                x = nx;
                y = ny;
            }
        }
        return next;
    };
    auto isGoal = [&](const State &state) {
        for (const auto &[x, y] : state) {
            if (!shelters[(size_t)x][(size_t)y])
                return false;
        }
        return true;
    };
    auto heuristic = [&](const State &state) {
        int h = 0;
        for (const auto &[x, y] : state)
            h = max(h, shelterDist[(size_t)x][(size_t)y]);
        return h;
    };

    IDAStar<State, StateHash> ida(moveCount, nextState, isGoal, heuristic);
    AStar<State, StateHash> a(moveCount, nextState, isGoal, heuristic);

    auto timed = [&](const char *name, const auto &solver) {
        const auto start = chrono::steady_clock::now();
        const int steps = reachable ? solver.solve(initial) : -1;
        const double ms =
            reachable ? chrono::duration<double, milli>(chrono::steady_clock::now() - start).count()
                      : 0;
        cerr << fixed << setprecision(3) << "  " << name << "  " << steps << " moves  (" << ms
             << " ms)\n";
        return steps;
    };

    const int idaSteps = timed("IDA*", ida);
    const int aSteps = timed("A*  ", a);
    if (idaSteps != aSteps) {
        cerr << "  Search results differ\n";
        exit(1);
    }
    return idaSteps;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream in("day10_astar_stress_test.txt");
    string line;

    long long tot = 1;
    int testcase = 0;

    const auto start = chrono::steady_clock::now();

    while (getline(in, line)) {
        if (line.empty())
            continue;

        Grid grid{line};

        while (getline(in, line) && !line.empty())
            grid.push_back(line);

        cerr << "Case " << ++testcase << '\n';
        tot *= solve(grid);
    }

    const auto end = chrono::steady_clock::now();

    const double totalMs = chrono::duration<double, milli>(end - start).count();

    cout << tot << '\n';

    cerr << "Total time: " << fixed << setprecision(3) << totalMs << " ms\n";
}
