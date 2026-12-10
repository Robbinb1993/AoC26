#include <bits/stdc++.h>
using namespace std;

const int DX[4] = {-1, 0, 1, 0};
const int DY[4] = {0, 1, 0, -1};

int N, M;
int traceCount = 0;

class DSU {
private:
    std::vector<int> parent, size;

public:
    DSU(const int n) {
        parent.assign(n, 0);
        size.assign(n, 1);
        std::iota(parent.begin(), parent.end(), 0);
    }
    int getSetSize(int v);
    int findSetParent(int v);
    bool sameSet(int a, int b);
    void uniteSets(int a, int b);
};

int DSU::getSetSize(int v) {
    int p = findSetParent(v);
    return size[p];
}

int DSU::findSetParent(int v) {
    if (v == parent[v])
        return v;
    return parent[v] = findSetParent(parent[v]);
}

bool DSU::sameSet(int a, int b) { return findSetParent(a) == findSetParent(b); }

void DSU::uniteSets(int a, int b) {
    a = findSetParent(a);
    b = findSetParent(b);
    if (a != b) {
        if (size[a] < size[b])
            std::swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    }
}

int getId(const int x, const int y) { return x * M + y; }

enum Direction { UP, RIGHT, DOWN, LEFT };

bool hasConnection(const char shape, const Direction dir) {
    switch (dir) {
    case UP:
        return shape == '|' || shape == 'L' || shape == 'J';
    case RIGHT:
        return shape == '-' || shape == 'L' || shape == 'F';
    case DOWN:
        return shape == '|' || shape == 'F' || shape == '7';
    case LEFT:
        return shape == '-' || shape == 'J' || shape == '7';
    }

    return false;
}

void addConnections(const int x, const int y, const vector<string> &grid, DSU &dsu) {
    for (int d = 0; d < 4; d++) {
        if (hasConnection(grid[x][y], Direction(d))) {
            const int nx = x + DX[d];
            const int ny = y + DY[d];

            dsu.uniteSets(getId(x, y), getId(nx, ny));
        }
    }
}

vector<pair<int, int>> getNeighbours(const int x, const int y, const char shape) {
    vector<pair<int, int>> neighbours;

    for (int d = 0; d < 4; d++) {
        if (hasConnection(shape, Direction(d)))
            neighbours.emplace_back(x + DX[d], y + DY[d]);
    }

    return neighbours;
}

bool isBlocking(const char neighbour, const Direction fromDir) {
    return neighbour != '.' && !hasConnection(neighbour, fromDir);
}

vector<char> getCandidates(const int x, const int y, const vector<string> &grid) {
    vector<char> candidates;

    for (const char shape : string("|-F7LJ")) {
        bool valid = true;

        for (int d = 0; d < 4; d++) {
            const char neighbour = grid[x + DX[d]][y + DY[d]];

            if (neighbour == '.')
                continue;

            const bool outgoing = hasConnection(shape, Direction(d));
            const bool incoming = hasConnection(neighbour, Direction((d + 2) % 4));

            if (outgoing != incoming) {
                valid = false;
                break;
            }
        }

        if (valid)
            candidates.push_back(shape);
    }

    return candidates;
}

bool tryPlace(const int x, const int y, vector<string> &grid, DSU &dsu, const bool useDSU) {
    if (grid[x][y] != '.')
        return false;

    const auto candidates = getCandidates(x, y, grid);

    if (candidates.empty())
        return false;

    if (candidates.size() == 1) {
        grid[x][y] = candidates.front();
        return true;
    }

    if (!useDSU)
        return false;

    vector<char> validCandidates;
    const int id = getId(x, y);

    for (const char candidate : candidates) {
        const auto neighbours = getNeighbours(x, y, candidate);

        const int n1 = getId(neighbours[0].first, neighbours[0].second);
        const int n2 = getId(neighbours[1].first, neighbours[1].second);

        if (dsu.sameSet(n1, n2)) {
            int cycleSize = dsu.getSetSize(n1);

            if (!dsu.sameSet(id, n1))
                cycleSize++;

            if (cycleSize < traceCount)
                continue;
        }

        if (!validCandidates.empty())
            return false;

        validCandidates.push_back(candidate);
    }

    if (validCandidates.empty())
        return false;

    grid[x][y] = validCandidates.front();
    return true;
}

bool deduceShapes(vector<string> &grid, DSU &dsu, const bool useDSU) {
    bool change = false;

    for (int i = 1; i < N - 1; i++) {
        for (int j = 1; j < M - 1; j++) {
            if (grid[i][j] == '.' && tryPlace(i, j, grid, dsu, useDSU)) {
                addConnections(i, j, grid, dsu);
                change = true;
            }
        }
    }

    return change;
}

int getPrintTime(const char shape) {
    switch (shape) {
    case '|':
        return 2;
    case '-':
        return 3;
    case 'F':
        return 5;
    case '7':
        return 7;
    case 'L':
        return 11;
    case 'J':
        return 13;
    }

    return 0;
}

long long calculateAnswer(const vector<string> &grid) {
    long long ans = 0;

    for (int i = 1; i < N - 1; i++) {
        for (int j = 1; j < M - 1; j++) {
            if (grid[i][j] != '.' && grid[i][j] != '#') {
                const long long factor = i + (j - 1) * 1000LL;
                ans += factor * getPrintTime(grid[i][j]);
            }
        }
    }

    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    const auto start = chrono::steady_clock::now();

    ifstream in("in.txt");

    vector<string> grid;
    string line;

    while (getline(in, line))
        grid.push_back("#" + line + "#");

    const string border(grid[0].size(), '#');

    grid.insert(grid.begin(), border);
    grid.push_back(border);

    N = int(grid.size());
    M = int(grid[0].size());

    for (int i = 1; i < N - 1; i++)
        for (int j = 1; j < M - 1; j++)
            if (grid[i][j] != '#')
                traceCount++;

    DSU dsu(N * M);

    for (int i = 1; i < N - 1; i++)
        for (int j = 1; j < M - 1; j++)
            addConnections(i, j, grid, dsu);

    while (deduceShapes(grid, dsu, false))
        ;

    cout << "Part 1: " << calculateAnswer(grid) << '\n';

    while (deduceShapes(grid, dsu, true))
        ;

    cout << "Part 2: " << calculateAnswer(grid) << '\n';

    const auto end = chrono::steady_clock::now();
    const double elapsedMs = chrono::duration<double, milli>(end - start).count();

    cout << "Execution time: " << elapsedMs << " ms\n";

    return 0;
}
