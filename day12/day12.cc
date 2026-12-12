#include <bits/stdc++.h>
#include "dijkstra.hpp"
using namespace std;

constexpr int LEVELS = 10;

const int DX[] = {-1, 0, 1, 0};
const int DY[] = {0, 1, 0, -1};

array<pair<int, int>, 4> doors;

int ROOM_SIZE;
map<char, vector<string>> recursiveGrids;
map<char, vector<string>> mundaneGrids;

enum Direction { N, E, S, W };

struct Edge {
    Direction from;
    Direction to;
    long long cost;
};

map<char, array<optional<vector<Edge>>, LEVELS + 1>> DP;

int getId(const int x, const int y, const Direction d) { return (x * ROOM_SIZE + y) * 4 + d; }

void solve(const char c, const int level) {
    if (DP[c][level].has_value())
        return;

    const auto &grid = level == LEVELS - 1 ? mundaneGrids.at(c) : recursiveGrids.at(c);

    for (int i = 0; i < ROOM_SIZE; i++)
        for (int j = 0; j < ROOM_SIZE; j++)
            if (grid[i][j] != '#')
                solve(grid[i][j], level + 1);

    Dijkstra dijkstra(ROOM_SIZE * ROOM_SIZE * 4);

    for (int i = 0; i < ROOM_SIZE; i++) {
        for (int j = 0; j < ROOM_SIZE; j++) {
            const char roomChar = grid[i][j];
            if (roomChar == '#')
                continue;
            const auto &edges = *DP[roomChar][level + 1];

            for (auto &edge : edges) {
                int fromId = getId(i, j, edge.from);
                int toId = getId(i, j, edge.to);
                dijkstra.addEdge(fromId, toId, edge.cost);
            }

            for (int k = 0; k < 4; k++) {
                int nx = i + DX[k];
                int ny = j + DY[k];
                if (nx >= 0 && nx < ROOM_SIZE && ny >= 0 && ny < ROOM_SIZE && grid[nx][ny] != '#') {
                    Direction fromDir = Direction(k);
                    Direction toDir = Direction((k + 2) % 4);

                    int fromId = getId(i, j, fromDir);
                    int toId = getId(nx, ny, toDir);

                    dijkstra.addEdge(fromId, toId, 1);
                }
            }
        }
    }

    vector<Edge> edges;

    for (int from = 0; from < 4; from++) {
        auto [x, y] = doors[from];
        Direction fromDir = Direction(from);
        int fromId = getId(x, y, fromDir);

        dijkstra.compute(fromId);

        for (int to = 0; to < 4; to++) {
            if (from != to) {
                auto [nx, ny] = doors[to];
                Direction toDir = Direction(to);
                int toId = getId(nx, ny, toDir);

                const long long cost = dijkstra.getDistance(toId);

                if (cost != LLONG_MAX)
                    edges.push_back({fromDir, toDir, cost});
            }
        }
    }

    DP[c][level] = move(edges);
}

void init() {
    doors = {{
        {0, ROOM_SIZE / 2},             // N
        {ROOM_SIZE / 2, ROOM_SIZE - 1}, // E
        {ROOM_SIZE - 1, ROOM_SIZE / 2}, // S
        {ROOM_SIZE / 2, 0}              // W
    }};

    vector<Edge> edges;

    // An empty cell is a room with 4 doors connected at zero cost
    for (int from = 0; from < 4; from++)
        for (int to = 0; to < 4; to++)
            if (from != to)
                edges.push_back({Direction(from), Direction(to), 0});

    DP['.'][LEVELS] = move(edges);
}

void readInput() {
    ifstream in("in.txt");

    string room, name;

    while (in >> room >> name) {
        const char c = name[1];

        string firstRow;
        in >> firstRow;

        ROOM_SIZE = int(firstRow.size());

        auto &recursive = recursiveGrids[c];
        auto &mundane = mundaneGrids[c];

        recursive.resize(ROOM_SIZE);
        mundane.resize(ROOM_SIZE);

        recursive[0] = firstRow;

        for (int i = 1; i < ROOM_SIZE; i++)
            in >> recursive[i];

        for (int i = 0; i < ROOM_SIZE; i++)
            in >> mundane[i];
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    readInput();

    init();

    solve('T', 0);

    auto &edges = *DP['T'][0];

    for (auto &e : edges) {
        if (e.from == Direction::W && e.to == Direction::E) {
            cout << e.cost << '\n';
            break;
        }
    }

    return 0;
}
