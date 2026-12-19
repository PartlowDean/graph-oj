

#include <algorithm>
#include <iostream>
#include <vector>

#include "graph/weighted_graph.hpp"

namespace gta {

class BellmanFord {
public:
    struct Edge {
        int u, v;
        long long w;
    };

    explicit BellmanFord(int n) : n_(n), dist_(n + 1, kInf), pre_(n + 1, -1) {}

    void addEdge(int u, int v, long long w) { edges_.push_back({u, v, w}); }


    bool run(int s) {
        std::fill(dist_.begin(), dist_.end(), kInf);
        std::fill(pre_.begin(), pre_.end(), -1);
        dist_[s] = 0;

        for (int round = 0; round < n_ - 1; ++round) {
            bool updated = false;
            for (const auto& e : edges_) {
                if (dist_[e.u] == kInf) continue;
                if (dist_[e.u] + e.w < dist_[e.v]) {
                    dist_[e.v] = dist_[e.u] + e.w;
                    pre_[e.v] = e.u;
                    updated = true;
                }
            }
            if (!updated) break;
        }

        for (const auto& e : edges_) {
            if (dist_[e.u] != kInf && dist_[e.u] + e.w < dist_[e.v]) return false;
        }
        return true;
    }

    const std::vector<long long>& dist() const { return dist_; }


    std::vector<int> path(int s, int t) const {
        std::vector<int> res;
        if (dist_[t] == kInf) return res;
        for (int cur = t; cur != -1; cur = pre_[cur]) {
            res.push_back(cur);
            if (cur == s) break;
        }
        std::reverse(res.begin(), res.end());
        if (res.empty() || res.front() != s) return {};
        return res;
    }

private:
    int n_;
    std::vector<Edge> edges_;
    std::vector<long long> dist_;
    std::vector<int> pre_;
};

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s;
    if (!(std::cin >> n >> m >> s)) return 0;

    gta::BellmanFord solver(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        solver.addEdge(u, v, w);
    }

    if (!solver.run(s)) {
        std::cout << "NEGATIVE CYCLE\n";
        return 0;
    }
    const auto& d = solver.dist();
    for (int v = 1; v <= n; ++v) {
        std::cout << (v > 1 ? " " : "");
        std::cout << (d[v] == gta::kInf ? -1 : d[v]);
    }
    std::cout << '\n';
    return 0;
}
