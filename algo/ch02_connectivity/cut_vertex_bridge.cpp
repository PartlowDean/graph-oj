

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "graph/graph.hpp"

namespace gta {

class CutVertexBridge {
public:
    struct Result {
        std::vector<int> cutVertices;
        std::vector<std::pair<int, int>> bridges;
    };

    explicit CutVertexBridge(const Graph& g)
        : n_(g.n()), adj_(n_ + 1), dfn_(n_ + 1, 0), low_(n_ + 1, 0), isCut_(n_ + 1, 0) {

        const auto& es = g.edges();
        for (int i = 0; i < static_cast<int>(es.size()); ++i) {
            adj_[es[i].first].push_back({es[i].second, i});
            adj_[es[i].second].push_back({es[i].first, i});
        }
    }

    Result run() {
        for (int s = 1; s <= n_; ++s) {
            if (dfn_[s] == 0) dfs(s, -1);
        }
        std::sort(res_.cutVertices.begin(), res_.cutVertices.end());
        for (auto& e : res_.bridges) {
            if (e.first > e.second) std::swap(e.first, e.second);
        }
        std::sort(res_.bridges.begin(), res_.bridges.end());
        return res_;
    }

private:
    void dfs(int u, int fromEdge) {
        dfn_[u] = low_[u] = ++timer_;
        int children = 0;
        for (auto [v, eid] : adj_[u]) {
            if (eid == fromEdge) continue;
            if (dfn_[v] == 0) {
                ++children;
                dfs(v, eid);
                low_[u] = std::min(low_[u], low_[v]);
                if (low_[v] > dfn_[u]) res_.bridges.emplace_back(u, v);
                if (fromEdge != -1 && low_[v] >= dfn_[u]) markCut(u);
            } else {

                low_[u] = std::min(low_[u], dfn_[v]);
            }
        }
        if (fromEdge == -1 && children >= 2) markCut(u);
    }

    void markCut(int u) {
        if (isCut_[u]) return;
        isCut_[u] = 1;
        res_.cutVertices.push_back(u);
    }

    int n_;
    std::vector<std::vector<std::pair<int, int>>> adj_;
    std::vector<int> dfn_, low_;
    std::vector<char> isCut_;
    int timer_ = 0;
    Result res_;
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

    gta::CutVertexBridge solver(g);
    auto r = solver.run();

    std::cout << r.cutVertices.size() << '\n';
    for (std::size_t i = 0; i < r.cutVertices.size(); ++i) {
        std::cout << (i ? " " : "") << r.cutVertices[i];
    }
    std::cout << '\n';
    std::cout << r.bridges.size() << '\n';
    for (auto [u, v] : r.bridges) std::cout << u << ' ' << v << '\n';
    return 0;
}
