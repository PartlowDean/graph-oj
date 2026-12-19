

#include <functional>
#include <iostream>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

#include "graph/weighted_graph.hpp"

namespace gta {

class Prim {
public:
    struct Chosen {
        int u, v;
        long long w;
    };

    explicit Prim(const WeightedGraph& g) : g_(g) {}


    std::pair<long long, std::vector<Chosen>> run(int start = 1) {
        const int n = g_.n();
        std::vector<long long> best(n + 1, kInf);
        std::vector<char> inTree(n + 1, 0);
        std::vector<int> preU(n + 1, 0);
        std::vector<long long> preW(n + 1, 0);

        using Node = std::pair<long long, int>;
        std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;

        best[start] = 0;
        pq.push({0, start});

        long long total = 0;
        std::vector<Chosen> chosen;

        while (!pq.empty()) {
            auto [w, u] = pq.top();
            pq.pop();
            if (inTree[u]) continue;
            inTree[u] = 1;
            total += w;
            if (preU[u] != 0) chosen.push_back({preU[u], u, w});

            for (const auto& e : g_.neighbors(u)) {
                if (inTree[e.to]) continue;
                if (e.w < best[e.to]) {
                    best[e.to] = e.w;
                    preU[e.to] = u;
                    preW[e.to] = e.w;
                    pq.push({e.w, e.to});
                }
            }
        }

        for (int v = 1; v <= n; ++v) {
            if (!inTree[v]) return {-1, {}};
        }
        return {total, chosen};
    }

private:
    const WeightedGraph& g_;
};

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;

    gta::WeightedGraph g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        g.addEdge(u, v, w);
    }

    gta::Prim solver(g);
    auto [total, chosen] = solver.run(1);
    std::cout << total << '\n';
    if (total >= 0) {
        for (const auto& e : chosen) std::cout << e.u << ' ' << e.v << ' ' << e.w << '\n';
    }
    return 0;
}
