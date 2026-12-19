

#include <iostream>
#include <queue>
#include <vector>

#include "graph/graph.hpp"

namespace gta {

class BipartiteChecker {
public:
    explicit BipartiteChecker(const Graph& g) : g_(g), color_(g.n() + 1, -1) {}

    bool run() {
        for (int s = 1; s <= g_.n(); ++s) {
            if (color_[s] != -1) continue;
            if (!bfsColor(s)) return false;
        }
        return true;
    }


    const std::vector<int>& colors() const { return color_; }

private:
    bool bfsColor(int s) {
        std::queue<int> q;
        color_[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : g_.neighbors(u)) {
                if (color_[v] == -1) {
                    color_[v] = color_[u] ^ 1;
                    q.push(v);
                } else if (color_[v] == color_[u]) {
                    return false;
                }
            }
        }
        return true;
    }

    const Graph& g_;
    std::vector<int> color_;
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

    gta::BipartiteChecker checker(g);
    bool ok = checker.run();
    std::cout << (ok ? "YES" : "NO") << '\n';
    if (ok) {
        const auto& c = checker.colors();
        for (int v = 1; v <= n; ++v) std::cout << (v > 1 ? " " : "") << c[v];
        std::cout << '\n';
    }
    return 0;
}
