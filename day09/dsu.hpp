#pragma once

#include <vector>
#include <numeric>
#include <utility>

class DSU {
private:
    std::vector<int> parent, size;

public:
    explicit DSU(const int n) : parent(n), size(n, 1) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int findSetParent(int v) {
        if (v == parent[v])
            return v;

        return parent[v] = findSetParent(parent[v]);
    }

    int getSetSize(int v) { return size[findSetParent(v)]; }

    bool sameSet(int a, int b) { return findSetParent(a) == findSetParent(b); }

    void uniteSets(int a, int b) {
        a = findSetParent(a);
        b = findSetParent(b);

        if (a == b)
            return;

        if (size[a] < size[b])
            std::swap(a, b);

        parent[b] = a;
        size[a] += size[b];
    }
};
