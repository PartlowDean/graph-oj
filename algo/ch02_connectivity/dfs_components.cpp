

#include <algorithm>
#include <iostream>
#include <vector>

#include "graph/graph.hpp"

namespace gta {

class ComponentFinder {
public:
    explicit ComponentFinder(const Graph& g) : g_(g), visited_(g.n() + 1, false) {}


    std::vector<std::vector<int>> run() {
        std::vector<std::vector<int>> comps;
        for (int s = 1; s <= g_.n(); ++s) {
            if (visited_[s]) continue;
            comps.push_back(explore(s));
        }
        std::sort(comps.begin(), comps.end(),
                  [](const std::vector<int>& a, const std::vector<int>& b) { return a[0] < b[0]; });
        return comps;
    }

private:

    std::vector<int> explore(int s) {
        std::vector<int> stk{s};
        visited_[s] = true;
        std::vector<int> verts;
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            verts.push_back(u);
            for (int v : g_.neighbors(u)) {
                if (!visited_[v]) {
                    visited_[v] = true;
                    stk.push_back(v);
                }
            }
        }
        std::sort(verts.begin(), verts.end());
        return verts;
    }

    const Graph& g_;
    std::vector<char> visited_;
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

    gta::ComponentFinder finder(g);
    auto comps = finder.run();
    std::cout << comps.size() << '\n';
    for (const auto& c : comps) {
        for (std::size_t i = 0; i < c.size(); ++i) std::cout << (i ? " " : "") << c[i];
        std::cout << '\n';
    }
    return 0;
}
