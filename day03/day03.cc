#include <bits/stdc++.h>
using namespace std;

pair<int, int> solve(const vector<string> &grid, const int N, const int M) {
    int part1 = 0;
    int part2 = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (grid[i][j] != '#')
                continue;

            for (int k = i; k < N; k++) {
                for (int l = j + 1; l < M; l++) {
                    if (grid[k][l] != '#')
                        continue;

                    int dx = k - i;
                    int dy = l - j;

                    int m = k + dy;
                    int n = l - dx;

                    if (m >= N || n < 0 || grid[m][n] != '#')
                        continue;

                    int o = m - dx;
                    int p = n - dy;

                    if (p < 0 || grid[o][p] != '#')
                        continue;

                    if (dx == 0)
                        part1++;

                    part2++;
                }
            }
        }
    }

    return {part1, part2};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ifstream in("in.txt");

    vector<string> grid;
    string row;

    while (in >> row)
        grid.push_back(row);

    int N = (int)grid.size();
    int M = (int)grid[0].size();

    auto [part1, part2] = solve(grid, N, M);

    cout << part1 << '\n';
    cout << part2 << '\n';

    return 0;
}
