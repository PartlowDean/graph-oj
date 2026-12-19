

#include <iostream>

#include "graph/flow.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s, t;
    if (!(std::cin >> n >> m >> s >> t)) return 0;

    gta::MaxFlow mf(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long c;
        std::cin >> u >> v >> c;
        mf.addEdge(u, v, c);
    }

    std::cout << mf.runDfs(s, t) << '\n';
    return 0;
}
