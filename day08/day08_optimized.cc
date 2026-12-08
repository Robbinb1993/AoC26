#include <bits/stdc++.h>
using namespace std;

constexpr int PRECALC_LENGTH = 50000;

string seed, prefix, reversedPrefix;
int seedLength;
long long pwStart, pwLength;

void init() {
    seedLength = int(seed.length());

    prefix = seed;
    prefix.reserve(PRECALC_LENGTH);

    for (int idx = 0; int(prefix.length()) < PRECALC_LENGTH; idx++)
        for (int j = 2 * idx; j >= idx && int(prefix.length()) < PRECALC_LENGTH; j--)
            prefix.push_back(prefix[j]);

    reversedPrefix = string(prefix.rbegin(), prefix.rend());
}

struct Block {
    int L, R;
    bool reversed;
};

Block findBlock(const long long pos, int candidateCount = INT_MAX, const bool reversed = false) {
    if (pos < int(prefix.length())) {
        const int p = int(pos);

        if (!reversed) {
            candidateCount = min(candidateCount, int(prefix.length()) - p);
            return {p, p + candidateCount - 1, false};
        }

        candidateCount = min(candidateCount, p + 1);
        return {p - candidateCount + 1, p, true};
    }

    const long long p = pos - seedLength;

    // Find the block index using the sum of an arithmetic progression
    const long long idx = (sqrtl(1 + 8.0L * p) - 1) / 2;

    const long long srcL = idx;
    const int len = int(idx + 1);

    const long long L = seedLength + idx * (idx + 1) / 2;
    const int offset = int(pos - L);

    // Keep all candidate characters within the current block
    candidateCount = min(candidateCount, reversed ? offset + 1 : len - offset);

    const int idxR = len - 1 - offset;
    const long long prevPos = srcL + idxR;

    return findBlock(prevPos, candidateCount, !reversed);
}

string findPassword(const long long start, const long long length) {
    string ans;
    ans.reserve(length);

    const long long end = start - 1 + length;

    for (long long pos = start - 1; pos < end;) {
        const auto block = findBlock(pos);
        const int count = min(block.R - block.L + 1, int(end - pos));

        if (block.reversed)
            ans.append(reversedPrefix, prefix.length() - 1 - block.R, count);
        else
            ans.append(prefix, block.L, count);

        pos += count;
    }

    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    const auto start = chrono::steady_clock::now();

    ifstream in("in.txt");

    string word;

    in >> word >> seed;
    in >> word >> word >> pwStart;
    in >> word >> word >> pwLength;

    init();

    const string ans1 = findPassword(pwStart, pwLength);
    const string ans2 = findPassword(pwStart + 100'000'000'000'000LL, pwLength);

    const auto end = chrono::steady_clock::now();
    const double elapsedMs = chrono::duration<double, milli>(end - start).count();

    cout << ans1 << '\n';
    cout << ans2 << '\n';
    cout << "Execution time: " << elapsedMs << " ms\n";

    return 0;
}
