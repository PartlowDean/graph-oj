

#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>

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

    long long flow = mf.runBfs(s, t);
    std::vector<char> inS = mf.sourceSide(s);

    std::vector<int> S;
    for (int v = 1; v <= n; ++v) {
        if (inS[v]) S.push_back(v);
    }
    auto cut = mf.cutEdges(inS);
    std::sort(cut.begin(), cut.end(), [](const gta::MaxFlow::CutEdge& a, const gta::MaxFlow::CutEdge& b) {
        return std::tie(a.u, a.v) < std::tie(b.u, b.v);
    });

    std::cout << flow << '\n';
    std::cout << S.size();
    for (int v : S) std::cout << ' ' << v;
    std::cout << '\n';
    std::cout << cut.size() << '\n';
    for (const auto& e : cut) std::cout << e.u << ' ' << e.v << ' ' << e.cap << '\n';
    return 0;
}
