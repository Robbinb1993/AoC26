#include <bits/stdc++.h>
using namespace std;

const string available = "roygbv";

bool tryMatchLetter(const string &s, string &pattern, const int idx, const int cycle) {
    char candidate = ' ';
    bool possible = true;

    for (int k = idx; k < int(s.length()) && possible; k += cycle) {
        if (s[k] != '?') {
            if (candidate == ' ') {
                candidate = s[k];
            } else if (candidate != s[k]) {
                possible = false;
            }
        }
    }

    if (!possible)
        return false;

    if (candidate == ' ')
        candidate = available[0];

    pattern[idx] = candidate;

    return true;
}

int solve(const string &s) {
    const int N = int(s.length());

    for (int cycle = 1; cycle <= N; cycle++) {
        string pattern = s.substr(0, cycle);
        bool possible = true;

        for (int k = 0; k < cycle; k++) {
            if (!tryMatchLetter(s, pattern, k, cycle)) {
                possible = false;
                break;
            }
        }

        if (possible)
            return cycle;
    }

    return N;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    const auto start = chrono::steady_clock::now();

    ifstream in("in.txt");

    long long part1 = 0;

    string S, M;

    while (in >> M) {
        part1 += solve(M);
        S += M;
    }

    int part2 = solve(S);

    const auto end = chrono::steady_clock::now();
    const double elapsedMs = chrono::duration<double, milli>(end - start).count();

    cout << part1 << '\n';
    cout << part2 << '\n';

    cout << "Execution time: " << elapsedMs << " ms\n";

    return 0;
}
