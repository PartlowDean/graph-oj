#include <bits/stdc++.h>
#include "graph/matching.hpp"
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    gta::Blossom solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u - 1, v - 1);
    }
    int k = solver.maxMatching();
    vector<pair<int, int>> res;
    for (int i = 0; i < n; i++) {
        if (solver.match[i] > i) res.push_back({i + 1, solver.match[i] + 1});
    }
    sort(res.begin(), res.end());
    cout << res.size() << '\n';
    for (auto [u, v] : res) cout << u << ' ' << v << '\n';
    return 0;
}
