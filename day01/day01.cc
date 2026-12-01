#include <bits/stdc++.h>
using namespace std;

const int K = 3;

long long part1(const vector<vector<int>> &buckets, int k) {
    long long result = 1;

    for (int f = (int)buckets.size() - 1; f > 0 && k > 0; f--) {
        for (int v : buckets[f]) {
            result *= v;

            if (--k == 0)
                break;
        }
    }

    return result;
}

long long part2(const vector<vector<int>> &buckets, int k) {
    long long result = 1;

    for (int f = 1; f < (int)buckets.size() && k > 0; f++) {
        for (int v : buckets[f]) {
            result *= v;

            if (--k == 0)
                break;
        }
    }

    return result;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ifstream in("in.txt");

    unordered_map<int, int> freq;
    int N = 0, v;

    while (in >> v) {
        freq[v]++;
        N++;
    }

    vector<vector<int>> buckets(N + 1);

    for (const auto &[val, count] : freq)
        buckets[count].push_back(val);

    cout << "Part 1: " << part1(buckets, K) << '\n';
    cout << "Part 2: " << part2(buckets, K) << '\n';

    return 0;
}
