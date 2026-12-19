

#include <algorithm>
#include <iostream>
#include <vector>

#include "graph/graph.hpp"

namespace gta {

class TarjanScc {
public:
    explicit TarjanScc(const DiGraph& g)
        : g_(g), dfn_(g.n() + 1, 0), low_(g.n() + 1, 0), inStack_(g.n() + 1, 0) {
        compId_.assign(g.n() + 1, -1);
    }

    std::vector<std::vector<int>> run() {
        for (int s = 1; s <= g_.n(); ++s) {
            if (dfn_[s] == 0) dfs(s);
        }
        for (auto& c : comps_) std::sort(c.begin(), c.end());
        std::sort(comps_.begin(), comps_.end(),
                  [](const std::vector<int>& a, const std::vector<int>& b) { return a[0] < b[0]; });
        return comps_;
    }


    const std::vector<int>& compId() const { return compId_; }

private:
    void dfs(int u) {
        dfn_[u] = low_[u] = ++timer_;
        stk_.push_back(u);
        inStack_[u] = 1;
        for (int v : g_.neighbors(u)) {
            if (dfn_[v] == 0) {
                dfs(v);
                low_[u] = std::min(low_[u], low_[v]);
            } else if (inStack_[v]) {

                low_[u] = std::min(low_[u], dfn_[v]);
            }
        }
        if (low_[u] == dfn_[u]) {
            std::vector<int> comp;
            while (true) {
                int v = stk_.back();
                stk_.pop_back();
                inStack_[v] = 0;
                compId_[v] = static_cast<int>(comps_.size());
                comp.push_back(v);
                if (v == u) break;
            }
            comps_.push_back(std::move(comp));
        }
    }

    const DiGraph& g_;
    std::vector<int> dfn_, low_, compId_;
    std::vector<int> stk_;
    std::vector<char> inStack_;
    std::vector<std::vector<int>> comps_;
    int timer_ = 0;
};

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    gta::DiGraph g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        g.addEdge(u, v);
    }

    gta::TarjanScc solver(g);
    auto comps = solver.run();
    std::cout << comps.size() << '\n';
    for (const auto& c : comps) {
        for (std::size_t i = 0; i < c.size(); ++i) std::cout << (i ? " " : "") << c[i];
        std::cout << '\n';
    }
    return 0;
}
