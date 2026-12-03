#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1001;

vector<bitset<MAXN>> treesInRow;

void init(const vector<string> &grid, const int N, const int M) {
    treesInRow.assign(N, bitset<MAXN>{});

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            if (grid[i][j] == '#') {
                treesInRow[i].set(j);
            }
        }
    }
}

long long part1(const int N, const int M) {
    long long totalTrees = 0;

    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N && j - i < M; ++j) {
            int len = j - i;
            bitset<MAXN> treesInBothRows = treesInRow[i] & treesInRow[j];
            bitset<MAXN> treesInAllCorners = treesInBothRows & (treesInBothRows >> len);
            totalTrees += treesInAllCorners.count();
        }
    }

    return totalTrees;
}

long long part2(const int N, const int M) {
    long long totalTrees = 0;

    for (int i = 0; i < N; ++i) {
        const int maxLen = min(N - 1 - i, M - 1);

        for (int dx = 0; dx < maxLen; dx++) {
            for (int dy = 1; dx + dy <= maxLen; dy++) {
                bitset<MAXN> treesNorthCorner = treesInRow[i];
                bitset<MAXN> treesEastCorner = treesInRow[i + dx] >> dy;
                bitset<MAXN> treesSouthCorner = (dy >= dx) ? (treesInRow[i + dx + dy] >> (dy - dx))
                                                           : (treesInRow[i + dx + dy] << (dx - dy));
                bitset<MAXN> treesWestCorner = treesInRow[i + dy] << dx;
                totalTrees +=
                    (treesNorthCorner & treesEastCorner & treesSouthCorner & treesWestCorner)
                        .count();
            }
        }
    }

    return totalTrees;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    const auto start = chrono::steady_clock::now();

    ifstream in("in.txt");

    vector<string> grid;
    string row;

    while (in >> row)
        grid.push_back(row);

    int N = (int)grid.size();
    int M = (int)grid[0].size();

    init(grid, N, M);

    long long part1Ans = part1(N, M);
    long long part2Ans = part2(N, M);

    const auto end = chrono::steady_clock::now();
    const double elapsedMs = chrono::duration<double, milli>(end - start).count();

    cout << part1Ans << '\n';
    cout << part2Ans << '\n';

    cout << "Execution time: " << elapsedMs << " ms\n";

    return 0;
}
