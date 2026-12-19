#include <bits/stdc++.h>
using namespace std;

class MaximalMatching {
public:
    int n;
    vector<pair<int, int>> edges;

    explicit MaximalMatching(int n) : n(n) {}

    void addEdge(int u, int v) {
        edges.push_back({u, v});
    }

    vector<pair<int, int>> run() {
        vector<char> used(n + 1, 0);
        vector<pair<int, int>> res;
        for (auto [u, v] : edges) {
            if (used[u] || used[v]) continue;
            used[u] = used[v] = 1;
            res.push_back({u, v});
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    MaximalMatching solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    auto res = solver.run();
    cout << res.size() << '\n';
    for (auto [u, v] : res) cout << u << ' ' << v << '\n';
    return 0;
}
