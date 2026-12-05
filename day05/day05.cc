#include <bits/stdc++.h>
using namespace std;

const int MAX_VALUE = 9999;

int applyInstruction(const int v, const string &s) {
    if (s == "bksp")
        return v / 10;

    if (s == "oct") {
        stringstream ss;
        ss << oct << v;
        return stoi(ss.str());
    }

    if (s[0] == '*')
        return v * (s[1] - '0');

    if (s[0] == '/')
        return v / (s[1] - '0');

    if (s.find("->") != string::npos) {
        string curr = to_string(v);
        replace(curr.begin(), curr.end(), s[0], s[3]);
        return stoi(curr);
    }

    return v * 10 + (s[0] - '0');
}

pair<int, int> BFS(const vector<string> &instructions) {
    vector<int> visited(MAX_VALUE + 1, -1);
    visited[0] = 0;

    queue<int> Q;
    Q.push(0);

    int part1 = 0;
    int part2 = 0;

    while (!Q.empty()) {
        int u = Q.front();
        Q.pop();

        for (const string &s : instructions) {
            int v = applyInstruction(u, s);

            if (v < 0 || v > MAX_VALUE || visited[v] != -1)
                continue;

            visited[v] = visited[u] + 1;
            Q.push(v);

            if (visited[v] <= 3)
                part1 += v;

            part2 += v;
        }
    }

    return {part1, part2};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    const auto start = chrono::steady_clock::now();

    ifstream in("in.txt");

    vector<string> instructions;
    string s;

    while (in >> s)
        instructions.push_back(s.substr(1, s.size() - 2));

    auto [part1, part2] = BFS(instructions);

    const auto end = chrono::steady_clock::now();
    const double elapsedMs = chrono::duration<double, milli>(end - start).count();

    cout << part1 << '\n';
    cout << part2 << '\n';
    cout << "Execution time: " << elapsedMs << " ms\n";

    return 0;
}
