#include <bits/stdc++.h>
using namespace std;

string seed;
int seedLength;
long long pwStart, pwLength;

char findChar(const long long pos) {
    if (pos < seedLength)
        return seed[pos];

    const long long p = pos - seedLength;

    // Find the block index using the sum of the arithmetic progression
    const long long idx = (sqrtl(1 + 8.0L * p) - 1) / 2;

    const long long srcL = idx;
    const long long len = idx + 1;

    const long long L = seedLength + idx * (idx + 1) / 2;
    const long long offset = pos - L;

    const long long idxR = len - 1 - offset;
    const long long prevPos = srcL + idxR;

    return findChar(prevPos);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    const auto start = chrono::steady_clock::now();

    ifstream in("in.txt");

    string word;

    in >> word >> seed;
    seedLength = int(seed.length());
    in >> word >> word >> pwStart;
    in >> word >> word >> pwLength;

    string ans1, ans2;

    for (long long pos = pwStart - 1; pos < pwStart - 1 + pwLength; pos++)
        ans1 += findChar(pos);

    pwStart += 100'000'000'000'000LL;

    for (long long pos = pwStart - 1; pos < pwStart - 1 + pwLength; pos++)
        ans2 += findChar(pos);

    const auto end = chrono::steady_clock::now();
    const double elapsedMs = chrono::duration<double, milli>(end - start).count();

    cout << ans1 << '\n';
    cout << ans2 << '\n';
    cout << "Execution time: " << elapsedMs << " ms\n";

    return 0;
}
