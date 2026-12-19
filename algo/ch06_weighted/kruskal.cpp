

#include <algorithm>
#include <iostream>
#include <numeric>
#include <tuple>
#include <vector>

#include "graph/dsu.hpp"

namespace gta {

class Kruskal {
public:
    struct Edge {
        int u, v;
        long long w;
    };

    explicit Kruskal(int n) : n_(n), dsu_(n) {}

    void addEdge(int u, int v, long long w) { edges_.push_back({u, v, w}); }


    std::pair<long long, std::vector<Edge>> run() {
        std::sort(edges_.begin(), edges_.end(),
                  [](const Edge& a, const Edge& b) { return a.w < b.w; });

        long long total = 0;
        std::vector<Edge> chosen;
        for (const auto& e : edges_) {
            if (dsu_.unite(e.u, e.v)) {
                total += e.w;
                chosen.push_back(e);
                if (static_cast<int>(chosen.size()) == n_ - 1) break;
            }
        }
        if (static_cast<int>(chosen.size()) != n_ - 1) return {-1, {}};
        return {total, chosen};
    }

private:
    int n_;
    DisjointSet dsu_;
    std::vector<Edge> edges_;
};

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    gta::Kruskal solver(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        solver.addEdge(u, v, w);
    }

    auto [total, chosen] = solver.run();
    std::cout << total << '\n';
    if (total >= 0) {
        for (const auto& e : chosen) std::cout << e.u << ' ' << e.v << ' ' << e.w << '\n';
    }
    return 0;
}
