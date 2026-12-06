#include <bits/stdc++.h>
using namespace std;

constexpr pair<int, int> ANCHOR1 = {47, 30};
constexpr pair<int, int> ANCHOR2 = {29, 59};
constexpr pair<int, int> ANCHOR3 = {56, 35};

constexpr int TARGET = 2026;

vector<vector<int>> adj;

vector<vector<int>> buildGrid(const int source) {
    vector<vector<int>> grid(1);
    vector<bool> visited(adj.size(), false);

    int u = source;

    // Build the first row until the next corner is reached
    while (true) {
        grid[0].push_back(u);
        visited[u] = true;

        if (u != source && adj[u].size() == 2)
            break;

        for (int v : adj[u]) {
            if (!visited[v] && adj[v].size() <= 3) {
                u = v;
                break;
            }
        }
    }

    const int M = int(grid[0].size());

    // Build the remaining rows
    while (true) {
        vector<int> row;

        for (int j = 0; j < M; j++) {
            for (int v : adj[grid.back()[j]]) {
                if (!visited[v]) {
                    row.push_back(v);
                    visited[v] = true;
                    break;
                }
            }
        }

        if (row.empty())
            break;

        grid.push_back(move(row));
    }

    return grid;
}

vector<pair<int, int>> getCoordinates(const vector<vector<int>> &grid) {
    const int N = int(grid.size());
    const int M = int(grid[0].size());

    vector<pair<int, int>> points(4);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            const int u = grid[i][j];

            if (u >= 1 && u <= 3)
                points[u - 1] = {i, j};
            else if (u == TARGET)
                points[3] = {i, j};
        }
    }

    return points;
}

void rotatePoints(vector<pair<int, int>> &points) {
    for (auto &[x, y] : points) {
        const int tmp = x;
        x = -y;
        y = tmp;
    }
}

void flipPoints(vector<pair<int, int>> &points) {
    for (auto &[x, y] : points)
        x = -x;
}

pair<int, int> orientPoints(vector<pair<int, int>> points) {
    for (int flip = 0; flip < 2; flip++) {
        for (int rot = 0; rot < 4; rot++) {
            const int dx = ANCHOR1.first - points[0].first;
            const int dy = ANCHOR1.second - points[0].second;

            if (make_pair(points[1].first + dx, points[1].second + dy) == ANCHOR2 &&
                make_pair(points[2].first + dx, points[2].second + dy) == ANCHOR3)
                return {points[3].first + dx, points[3].second + dy};

            rotatePoints(points);
        }

        flipPoints(points);
    }

    throw runtime_error("No valid orientation found");
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    const auto start = chrono::steady_clock::now();

    ifstream in("in.txt");

    string s;

    while (in >> s) {
        int pos = s.find('-');
        int u = stoi(s.substr(0, pos));

        if (u >= int(adj.size()))
            adj.resize(u + 1);

        stringstream ss(s.substr(pos + 1));
        string child;

        while (getline(ss, child, ',')) {
            int v = stoi(child);

            if (v >= int(adj.size()))
                adj.resize(v + 1);

            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    int source = -1;

    for (int u = 0; u < int(adj.size()); u++) {
        if (adj[u].size() == 2) {
            source = u;
            break;
        }
    }

    auto grid = buildGrid(source);

    const int N = int(grid.size());
    const int M = int(grid[0].size());
    const int part1 = grid[N / 2][M / 2];

    auto points = getCoordinates(grid);
    auto [x, y] = orientPoints(points);

    const auto end = chrono::steady_clock::now();
    const double elapsedMs = chrono::duration<double, milli>(end - start).count();

    cout << part1 << '\n';
    cout << x << ',' << y << '\n';
    cout << "Execution time: " << elapsedMs << " ms\n";

    return 0;
}
