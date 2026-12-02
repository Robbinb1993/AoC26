#include <bits/stdc++.h>
using namespace std;

const string PATH = "roygbv";

int getDistance(const char c, int &idx) {
    int dist = 0;

    do {
        idx = (idx + 1) % PATH.size();
        dist++;
    } while (PATH[idx] != c);

    return dist;
}

int part1(const string &s) {
    int idx = 0;
    int total = 0;

    for (char c : s)
        total += getDistance(c, idx);

    return total;
}

int part2(const string &s) {
    map<char, int> counts;

    for (char c : s)
        counts[c]++;

    int idx = 0;
    int total = 0;

    for (char c : string("rvbgyo")) {
        int count = counts[c];

        if (count == 0)
            continue;

        total += getDistance(c, idx);
        total += (count - 1) * PATH.size();
    }

    return total;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ifstream in("in.txt");
    string s;

    long long total1 = 0;
    long long total2 = 0;

    while (in >> s) {
        total1 += part1(s);
        total2 += part2(s);
    }

    cout << total1 << '\n';
    cout << total2 << '\n';

    return 0;
}
