
#include <bits/stdc++.h>
#include "gauss.hpp"

using namespace std;

constexpr string TARGET1 = "SHOVEL";
constexpr string TARGET2 = "X";

struct Equation {
    vector<pair<int, long double>> terms;
    pair<long long, long long> values{};
};

map<string, int> nameToId;
vector<Equation> equations;

int getId(const string &name) {
    return nameToId.try_emplace(name, int(nameToId.size())).first->second;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    const auto start = chrono::steady_clock::now();

    ifstream in("in.txt");
    string s;

    while (getline(in, s)) {
        stringstream ss(s);
        string name, word;
        ss >> name >> word >> word;

        const int id = getId(name);
        Equation equation{};
        char comma;

        if (word == "at") {
            ss >> equation.values.first >> comma >> equation.values.second;

            equation.terms = {{id, 1}};
        } else if (word == "between") {
            string dep1, dep2;
            ss >> dep1 >> word >> dep2;

            const int id1 = getId(dep1);
            const int id2 = getId(dep2);

            equation.terms = {{id, -2}, {id1, 1}, {id2, 1}};
            equation.values = {0, 0};
        } else {
            stringstream offset(word);
            offset >> equation.values.first >> comma >> equation.values.second;

            string dep;
            ss >> word >> dep;

            const int depId = getId(dep);
            equation.terms = {{id, 1}, {depId, -1}};
        }

        equations.push_back(move(equation));
    }

    const int N = int(nameToId.size());

    GaussianElimination gaussX(N), gaussY(N);

    for (const auto &equation : equations) {
        gaussX.addEquation(equation.terms, equation.values.first);
        gaussY.addEquation(equation.terms, equation.values.second);
    }

    auto xSolution = gaussX.solve();
    auto ySolution = gaussY.solve();

    const auto end = chrono::steady_clock::now();
    const double elapsedMs = chrono::duration<double, milli>(end - start).count();

    for (const auto &target : {TARGET1, TARGET2}) {
        const int id = nameToId.at(target);

        cout << llround(*xSolution[id]) << "," << llround(*ySolution[id]) << '\n';
    }

    cout << "Execution time: " << elapsedMs << " ms\n";

    return 0;
}
