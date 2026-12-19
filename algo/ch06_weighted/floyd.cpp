

#include <algorithm>
#include <iostream>
#include <vector>

#include "graph/weighted_graph.hpp"

namespace gta {

class Floyd {
public:
    explicit Floyd(int n) : n_(n), d_(n + 1, std::vector<long long>(n + 1, kInf)) {
        for (int i = 1; i <= n_; ++i) d_[i][i] = 0;
    }

    void addEdge(int u, int v, long long w) { d_[u][v] = std::min(d_[u][v], w); }

    void run() {
        for (int k = 1; k <= n_; ++k) {
            for (int i = 1; i <= n_; ++i) {
                if (d_[i][k] == kInf) continue;
                for (int j = 1; j <= n_; ++j) {
                    if (d_[k][j] == kInf) continue;
                    d_[i][j] = std::min(d_[i][j], d_[i][k] + d_[k][j]);
                }
            }
        }
    }

    bool hasNegativeCycle() const {
        for (int i = 1; i <= n_; ++i) {
            if (d_[i][i] < 0) return true;
        }
        return false;
    }

    const std::vector<std::vector<long long>>& dist() const { return d_; }

private:
    int n_;
    std::vector<std::vector<long long>> d_;
};

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;

    gta::Floyd solver(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        solver.addEdge(u, v, w);
    }
    solver.run();

    if (solver.hasNegativeCycle()) {
        std::cout << "NEGATIVE CYCLE\n";
        return 0;
    }
    const auto& d = solver.dist();
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            std::cout << (j > 1 ? " " : "");
            std::cout << (d[i][j] == gta::kInf ? -1 : d[i][j]);
        }
        std::cout << '\n';
    }
    return 0;
}
