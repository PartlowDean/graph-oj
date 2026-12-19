#include <bits/stdc++.h>
using namespace std;

class SpanningForest {
public:
    int n;
    vector<vector<int>> g;

    explicit SpanningForest(int n) : n(n), g(n + 1) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<pair<int, int>> run() {
        vector<pair<int, int>> res;
        vector<char> vis(n + 1, 0);
        for (int s = 1; s <= n; s++) {
            if (vis[s]) continue;
            vis[s] = 1;
            queue<int> q;
            q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                sort(g[u].begin(), g[u].end());
                for (int v : g[u]) {
                    if (!vis[v]) {
                        vis[v] = 1;
                        res.push_back({u, v});
                        q.push(v);
                    }
                }
            }
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    SpanningForest solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    vector<pair<int, int>> res = solver.run();
    cout << res.size() << '\n';
    for (auto [u, v] : res) cout << u << ' ' << v << '\n';
    return 0;
}
