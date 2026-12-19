

#include <algorithm>
#include <iostream>
#include <set>
#include <utility>
#include <vector>

#include "graph/graph.hpp"

namespace gta {

class GraphOps {
public:
    using EdgeSet = std::set<std::pair<int, int>>;

    explicit GraphOps(int n1) : n1_(n1) {}

    void addEdge(int u, int v) {
        if (u > v) std::swap(u, v);
        e1_.insert({u, v});
    }

    void setSecond(int n2, const std::vector<std::pair<int, int>>& edges) {
        n2_ = n2;
        for (auto [u, v] : edges) {
            if (u > v) std::swap(u, v);
            e2_.insert({u, v});
        }
    }


    std::pair<int, EdgeSet> complement() const {
        EdgeSet res;
        for (int u = 1; u <= n1_; ++u) {
            for (int v = u + 1; v <= n1_; ++v) {
                if (!e1_.count({u, v})) res.insert({u, v});
            }
        }
        return {n1_, res};
    }

    std::pair<int, EdgeSet> unionWith() const {
        EdgeSet res = e1_;
        res.insert(e2_.begin(), e2_.end());
        return {std::max(n1_, n2_), res};
    }

    std::pair<int, EdgeSet> intersect() const {
        EdgeSet res;
        for (const auto& e : e1_) {
            if (e2_.count(e)) res.insert(e);
        }
        return {std::max(n1_, n2_), res};
    }

    std::pair<int, EdgeSet> difference() const {
        EdgeSet res;
        for (const auto& e : e1_) {
            if (!e2_.count(e)) res.insert(e);
        }
        return {std::max(n1_, n2_), res};
    }


    std::pair<int, EdgeSet> cartesian() const {
        EdgeSet res;
        auto id = [&](int u, int v) { return (u - 1) * n2_ + v; };

        for (const auto& [a, b] : e1_) {
            for (int v = 1; v <= n2_; ++v) {
                int x = id(a, v), y = id(b, v);
                if (x > y) std::swap(x, y);
                res.insert({x, y});
            }
        }

        for (const auto& [a, b] : e2_) {
            for (int u = 1; u <= n1_; ++u) {
                int x = id(u, a), y = id(u, b);
                if (x > y) std::swap(x, y);
                res.insert({x, y});
            }
        }
        return {n1_ * n2_, res};
    }


    std::pair<int, EdgeSet> induced(const std::vector<int>& vertices) const {
        std::vector<char> keep(n1_ + 1, 0);
        for (int v : vertices) {
            if (v >= 1 && v <= n1_) keep[v] = 1;
        }
        EdgeSet res;
        for (const auto& e : e1_) {
            if (keep[e.first] && keep[e.second]) res.insert(e);
        }
        return {n1_, res};
    }

private:
    int n1_ = 0;
    int n2_ = 0;
    EdgeSet e1_;
    EdgeSet e2_;
};

}

static void readEdges(int m, std::vector<std::pair<int, int>>& out) {
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        out.emplace_back(u, v);
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int op;
    if (!(std::cin >> op)) return 0;

    int n1, m1;
    std::cin >> n1 >> m1;
    std::vector<std::pair<int, int>> e1;
    readEdges(m1, e1);

    gta::GraphOps ops(n1);
    for (auto [u, v] : e1) ops.addEdge(u, v);

    std::pair<int, std::set<std::pair<int, int>>> ans;

    if (op == 0) {
        ans = ops.complement();
    } else if (op == 5) {
        int k;
        std::cin >> k;
        std::vector<int> vs(k);
        for (int i = 0; i < k; ++i) std::cin >> vs[i];
        ans = ops.induced(vs);
    } else {
        int n2, m2;
        std::cin >> n2 >> m2;
        std::vector<std::pair<int, int>> e2;
        readEdges(m2, e2);
        ops.setSecond(n2, e2);
        switch (op) {
            case 1: ans = ops.unionWith(); break;
            case 2: ans = ops.intersect(); break;
            case 3: ans = ops.difference(); break;
            case 4: ans = ops.cartesian(); break;
            default: return 0;
        }
    }

    std::cout << ans.first << ' ' << ans.second.size() << '\n';
    for (const auto& [u, v] : ans.second) std::cout << u << ' ' << v << '\n';
    return 0;
}
