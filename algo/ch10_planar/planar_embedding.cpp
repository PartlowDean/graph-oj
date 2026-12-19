#include <bits/stdc++.h>
#include "graph/planarity.hpp"
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    gta::Planarity solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    vector<vector<int>> faces = solver.faces(n);
    if (faces.empty()) {
        cout << (m == 0 ? "0" : "NO") << '\n';
        return 0;
    }
    cout << faces.size() << '\n';
    for (auto& f : faces) {
        cout << f.size();
        for (int v : f) cout << ' ' << v;
        cout << '\n';
    }
    return 0;
}
