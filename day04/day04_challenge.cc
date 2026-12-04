#include <bits/stdc++.h>
#include "fft.hpp"
using namespace std;

const string available = "roygbv";

int solve(const string &S) {
    const int N = int(S.length());

    vector<long long> A(N, 0);
    vector<bool> conflict(N, false);

    for (int i = 0; i < N; i++)
        A[i] = (S[i] != '?');

    for (char c : available) {
        vector<long long> C(N), B_rev(N);

        for (int i = 0; i < N; i++) {
            C[i] = A[i] - (S[i] == c);
            B_rev[N - 1 - i] = (S[i] == c);
        }

        auto result = FFT::multiply(C, B_rev);

        for (int k = 0; k < int(result.size()); k++) {
            if (result[k] > 0)
                conflict[abs(k - (N - 1))] = true;
        }
    }

    for (int cycle = 1; cycle <= N; cycle++) {
        bool possible = true;

        for (int d = cycle; d < N; d += cycle) {
            if (conflict[d]) {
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
