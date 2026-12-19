

#include <algorithm>
#include <iostream>
#include <vector>

#include "graph/graph.hpp"

namespace gta {

class VertexCoverApprox {
public:
    explicit VertexCoverApprox(const Graph& g) : g_(g) {}


    std::vector<int> run() {
        std::vector<char> covered(g_.n() + 1, 0);
        for (const auto& [u, v] : g_.edges()) {
            if (covered[u] || covered[v]) continue;
            covered[u] = covered[v] = 1;
            maximalMatching_.push_back({u, v});
        }
        std::vector<int> cover;
        for (int v = 1; v <= g_.n(); ++v) {
            if (covered[v]) cover.push_back(v);
        }
        return cover;
    }

    const std::vector<std::pair<int, int>>& maximalMatching() const { return maximalMatching_; }

private:
    const Graph& g_;
    std::vector<std::pair<int, int>> maximalMatching_;
};

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    gta::Graph g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        g.addEdge(u, v);
    }

    gta::VertexCoverApprox solver(g);
    auto cover = solver.run();
    std::cout << cover.size() << '\n';
    for (std::size_t i = 0; i < cover.size(); ++i) std::cout << (i ? " " : "") << cover[i];
    std::cout << '\n';
    return 0;
}
