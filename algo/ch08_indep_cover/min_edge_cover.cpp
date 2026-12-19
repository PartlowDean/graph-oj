#include <bits/stdc++.h>
#include "graph/matching.hpp"
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    gta::Blossom solver(n);
    vector<vector<int>> adj(n + 1);
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        edges[i] = {u, v};
        solver.addEdge(u - 1, v - 1);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    solver.maxMatching();
    vector<char> covered(n + 1, 0);
    vector<pair<int, int>> res;
    for (int i = 0; i < n; i++) {
        if (solver.match[i] > i) {
            int u = i + 1, v = solver.match[i] + 1;
            res.push_back({u, v});
            covered[u] = covered[v] = 1;
        }
    }
    for (int v = 1; v <= n; v++) {
        if (covered[v]) continue;
        if (adj[v].empty()) {
            cout << -1 << '\n';
            return 0;
        }
        int u = adj[v][0];
        res.push_back({v, u});
        covered[v] = covered[u] = 1;
    }
    sort(res.begin(), res.end());
    cout << res.size() << '\n';
    for (auto [u, v] : res) cout << u << ' ' << v << '\n';
    return 0;
}
