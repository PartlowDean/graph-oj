

#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

#include "graph/weighted_graph.hpp"

namespace gta {

class Dijkstra {
public:
    explicit Dijkstra(const WeightedGraph& g) : g_(g), dist_(g.n() + 1, kInf) {}


    void run(int from) {
        std::fill(dist_.begin(), dist_.end(), kInf);

        using Node = std::pair<long long, int>;
        std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;

        dist_[from] = 0;
        pq.push({0, from});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist_[u]) continue;
            for (const auto& e : g_.neighbors(u)) {
                if (dist_[u] + e.w < dist_[e.to]) {
                    dist_[e.to] = dist_[u] + e.w;
                    pq.push({dist_[e.to], e.to});
                }
            }
        }
    }

    const std::vector<long long>& dist() const { return dist_; }


    std::vector<int> path(int s, int t) const {
        std::vector<int> res;

        if (dist_[t] >= kInf) return res;
        int cur = t;
        res.push_back(cur);
        while (cur != s) {
            bool moved = false;
            for (const auto& e : g_.neighbors(cur)) {
                if (dist_[e.to] + e.w == dist_[cur]) {
                    cur = e.to;
                    res.push_back(cur);
                    moved = true;
                    break;
                }
            }
            if (!moved) break;
        }
        std::reverse(res.begin(), res.end());
        return res;
    }

private:
    const WeightedGraph& g_;
    std::vector<long long> dist_;
};

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s;
    if (!(std::cin >> n >> m >> s)) return 0;

    gta::WeightedGraph g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        g.addEdge(u, v, w);
    }

    gta::Dijkstra solver(g);
    solver.run(s);
    const auto& d = solver.dist();
    for (int v = 1; v <= n; ++v) {
        std::cout << (v > 1 ? " " : "");
        std::cout << (d[v] >= gta::kInf ? -1 : d[v]);
    }
    std::cout << '\n';
    return 0;
}
