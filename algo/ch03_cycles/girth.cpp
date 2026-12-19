#include <bits/stdc++.h>
using namespace std;

class Girth {
public:
    int n;
    vector<vector<int>> g;
    vector<pair<int, int>> edges;

    explicit Girth(int n) : n(n), g(n + 1) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
        edges.push_back({u, v});
    }

    int run() {
        int ans = INT_MAX;
        vector<int> dist(n + 1), par(n + 1);
        for (int s = 1; s <= n; s++) {
            fill(dist.begin(), dist.end(), -1);
            fill(par.begin(), par.end(), 0);
            queue<int> q;
            q.push(s);
            dist[s] = 0;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : g[u]) {
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        par[v] = u;
                        q.push(v);
                    }
                }
            }
            for (auto [u, v] : edges) {
                if (par[u] == v || par[v] == u) continue;
                if (dist[u] == -1 || dist[v] == -1) continue;
                ans = min(ans, dist[u] + dist[v] + 1);
            }
        }
        return ans == INT_MAX ? -1 : ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    Girth solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    cout << solver.run() << '\n';
    return 0;
}
