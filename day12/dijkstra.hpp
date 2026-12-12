#pragma once

#include <vector>
#include <queue>
#include <utility>
#include <functional>
#include <algorithm>
#include <climits>

class Dijkstra {
private:
    static constexpr long long INF = LLONG_MAX;

    std::vector<std::vector<std::pair<int, long long>>> adj;
    std::vector<long long> dist;

public:
    explicit Dijkstra(int n) : adj(n), dist(n, INF) {}

    void addEdge(int u, int v, long long w) { adj[u].emplace_back(v, w); }

    void compute(int src) {
        std::fill(dist.begin(), dist.end(), INF);

        std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>,
                            std::greater<>>
            pq;

        dist[src] = 0;
        pq.emplace(0, src);

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u])
                continue;

            for (const auto &[v, w] : adj[u]) {
                long long nextD = d + w;

                if (nextD < dist[v]) {
                    dist[v] = nextD;
                    pq.emplace(nextD, v);
                }
            }
        }
    }

    long long getDistance(int v) const { return dist[v]; }

    const std::vector<long long> &getDistances() const { return dist; }
};
