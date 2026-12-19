#include <bits/stdc++.h>
using namespace std;

class PlanarityNecessary {
public:
    int n;
    vector<vector<int>> g;

    explicit PlanarityNecessary(int n) : n(n), g(n + 1) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    string run(int m) {
        if (n < 3) return "MAYBE";
        vector<int> color(n + 1, -1);
        bool bipartite = true;
        for (int s = 1; s <= n; s++) {
            if (color[s] != -1) continue;
            color[s] = 0;
            queue<int> q;
            q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : g[u]) {
                    if (color[v] == -1) {
                        color[v] = color[u] ^ 1;
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        bipartite = false;
                    }
                }
            }
        }
        int limit = bipartite ? 2 * n - 4 : 3 * n - 6;
        return m > limit ? "NO" : "MAYBE";
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    PlanarityNecessary solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    cout << solver.run(m) << '\n';
    return 0;
}
