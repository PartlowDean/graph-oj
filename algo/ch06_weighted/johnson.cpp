

#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

#include "graph/weighted_graph.hpp"

namespace gta {

class Johnson {
public:
    explicit Johnson(int n) : n_(n), w_(n + 1, std::vector<long long>(n + 1, kInf)) {}

    void addEdge(int u, int v, long long w) { w_[u][v] = std::min(w_[u][v], w); }


    bool run() {
        std::vector<long long> h(n_ + 1, 0);


        for (int round = 0; round < n_ - 1; ++round) {
            bool updated = false;
            for (int u = 1; u <= n_; ++u) {
                if (h[u] == kInf) continue;
                for (int v = 1; v <= n_; ++v) {
                    if (w_[u][v] == kInf) continue;
                    if (h[u] + w_[u][v] < h[v]) {
                        h[v] = h[u] + w_[u][v];
                        updated = true;
                    }
                }
            }
            if (!updated) break;
        }
        for (int u = 1; u <= n_; ++u) {
            for (int v = 1; v <= n_; ++v) {
                if (w_[u][v] != kInf && h[u] + w_[u][v] < h[v]) return false;
            }
        }


        std::vector<std::vector<long long>> w2(n_ + 1, std::vector<long long>(n_ + 1, kInf));
        for (int u = 1; u <= n_; ++u) {
            for (int v = 1; v <= n_; ++v) {
                if (w_[u][v] != kInf) w2[u][v] = w_[u][v] + h[u] - h[v];
            }
        }


        d_.assign(n_ + 1, std::vector<long long>(n_ + 1, kInf));
        for (int s = 1; s <= n_; ++s) {
            std::vector<long long> dist(n_ + 1, kInf);
            using Node = std::pair<long long, int>;
            std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;
            dist[s] = 0;
            pq.push({0, s});
            while (!pq.empty()) {
                auto [du, u] = pq.top();
                pq.pop();
                if (du > dist[u]) continue;
                for (int v = 1; v <= n_; ++v) {
                    if (w2[u][v] == kInf) continue;
                    if (du + w2[u][v] < dist[v]) {
                        dist[v] = du + w2[u][v];
                        pq.push({dist[v], v});
                    }
                }
            }
            for (int v = 1; v <= n_; ++v) {
                if (dist[v] != kInf) d_[s][v] = dist[v] - h[s] + h[v];
            }
        }
        return true;
    }

    const std::vector<std::vector<long long>>& dist() const { return d_; }

private:
    int n_;
    std::vector<std::vector<long long>> w_;
    std::vector<std::vector<long long>> d_;
};

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;

    gta::Johnson solver(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        solver.addEdge(u, v, w);
    }

    if (!solver.run()) {
        std::cout << "NEGATIVE CYCLE\n";
        return 0;
    }
    const auto& d = solver.dist();
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            std::cout << (j > 1 ? " " : "");
            std::cout << (d[i][j] == gta::kInf ? -1 : d[i][j]);
        }
        std::cout << '\n';
    }
    return 0;
}
