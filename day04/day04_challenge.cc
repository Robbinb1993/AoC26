#include <bits/stdc++.h>
using namespace std;

const string available = "roygbv";

class FFT {
private:
    using cd = complex<double>;
    static constexpr double PI = 3.14159265358979323846;

    static void transform(vector<cd> &a, const bool invert) {
        int n = (int)a.size();

        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;

            for (; j & bit; bit >>= 1)
                j ^= bit;

            j ^= bit;

            if (i < j)
                swap(a[i], a[j]);
        }

        for (int len = 2; len <= n; len <<= 1) {
            double angle = 2 * PI / len * (invert ? -1 : 1);
            cd root(cos(angle), sin(angle));

            for (int i = 0; i < n; i += len) {
                cd w(1);

                for (int j = 0; j < len / 2; j++) {
                    cd u = a[i + j];
                    cd v = a[i + j + len / 2] * w;

                    a[i + j] = u + v;
                    a[i + j + len / 2] = u - v;

                    w *= root;
                }
            }
        }

        if (invert) {
            for (auto &x : a)
                x /= n;
        }
    }

public:
    static vector<long long> multiply(const vector<long long> &a, const vector<long long> &b) {
        if (a.empty() || b.empty())
            return {};

        int size = (int)(a.size() + b.size() - 1);
        int n = 1;

        while (n < size)
            n <<= 1;

        vector<cd> fa(a.begin(), a.end());
        vector<cd> fb(b.begin(), b.end());

        fa.resize(n);
        fb.resize(n);

        transform(fa, false);
        transform(fb, false);

        for (int i = 0; i < n; i++)
            fa[i] *= fb[i];

        transform(fa, true);

        vector<long long> result(size);

        for (int i = 0; i < size; i++)
            result[i] = llround(fa[i].real());

        return result;
    }
};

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
