

#include <algorithm>
#include <iostream>
#include <queue>
#include <tuple>
#include <vector>

#include "graph/weighted_graph.hpp"

namespace gta {

class DagDistance {
public:
    explicit DagDistance(int n) : n_(n), adj_(n + 1), indeg_(n + 1, 0) {}

    void addEdge(int u, int v, long long w) {
        adj_[u].push_back({v, w});
        ++indeg_[v];
    }


    bool topoSort() {
        std::queue<int> q;
        for (int v = 1; v <= n_; ++v) {
            if (indeg_[v] == 0) q.push(v);
        }
        order_.clear();
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order_.push_back(u);
            for (const auto& e : adj_[u]) {
                if (--indeg_[e.to] == 0) q.push(e.to);
            }
        }
        return static_cast<int>(order_.size()) == n_;
    }


    std::vector<long long> relax(int s, bool isMax) const {
        const long long INIT = isMax ? -kInf : kInf;
        std::vector<long long> d(n_ + 1, INIT);
        d[s] = 0;
        for (int u : order_) {
            if (d[u] == INIT) continue;
            for (const auto& e : adj_[u]) {
                long long cand = d[u] + e.w;
                if (isMax ? cand > d[e.to] : cand < d[e.to]) d[e.to] = cand;
            }
        }
        return d;
    }

    const std::vector<int>& order() const { return order_; }

private:
    int n_;
    std::vector<std::vector<WeightedGraph::Edge>> adj_;
    std::vector<int> indeg_;
    std::vector<int> order_;
};

}

static void printRow(const std::vector<long long>& d, int n, long long init) {
    for (int v = 1; v <= n; ++v) {
        std::cout << (v > 1 ? " " : "");
        std::cout << (d[v] == init ? -1 : d[v]);
    }
    std::cout << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s;
    if (!(std::cin >> n >> m >> s)) return 0;

    gta::DagDistance solver(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        solver.addEdge(u, v, w);
    }

    if (!solver.topoSort()) {
        std::cout << "NOT A DAG\n";
        return 0;
    }
    for (int i = 0; i < n; ++i) std::cout << (i ? " " : "") << solver.order()[i];
    std::cout << '\n';
    printRow(solver.relax(s, false), n, gta::kInf);
    printRow(solver.relax(s, true), n, -gta::kInf);
    return 0;
}
