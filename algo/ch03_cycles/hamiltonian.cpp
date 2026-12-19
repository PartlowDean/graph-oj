#include <bits/stdc++.h>
using namespace std;

class Hamiltonian {
public:
    int n;
    vector<vector<int>> g;
    vector<vector<char>> adj;
    vector<int> path;
    vector<char> vis;

    explicit Hamiltonian(int n) : n(n), g(n + 1), adj(n, vector<char>(n, 0)) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
        adj[u - 1][v - 1] = adj[v - 1][u - 1] = 1;
    }

    bool runDP(vector<int>& cyc) {
        if (n == 1) {
            cyc = {1};
            return true;
        }
        if (n == 2) return false;
        int SZ = 1 << n;
        vector<unsigned char> dp((size_t)SZ * n, 0);
        vector<signed char> par((size_t)SZ * n, -1);
        auto idx = [&](int mask, int v) { return (size_t)mask * n + v; };
        dp[idx(1, 0)] = 1;
        for (int mask = 1; mask < SZ; mask++) {
            if (!(mask & 1)) continue;
            for (int v = 0; v < n; v++) {
                if (!dp[idx(mask, v)]) continue;
                for (int u = 0; u < n; u++) {
                    if (mask & (1 << u)) continue;
                    if (!adj[v][u]) continue;
                    int nm = mask | (1 << u);
                    if (!dp[idx(nm, u)]) {
                        dp[idx(nm, u)] = 1;
                        par[idx(nm, u)] = (signed char)v;
                    }
                }
            }
        }
        int full = SZ - 1;
        for (int v = 1; v < n; v++) {
            if (dp[idx(full, v)] && adj[v][0]) {
                vector<int> p;
                int mask = full, cur = v;
                while (cur != -1) {
                    p.push_back(cur);
                    int pv = par[idx(mask, cur)];
                    mask ^= (1 << cur);
                    cur = pv;
                }
                reverse(p.begin(), p.end());
                cyc.clear();
                for (int x : p) cyc.push_back(x + 1);
                return true;
            }
        }
        return false;
    }

    bool dfs(int v, int cnt) {
        if (cnt == n) return adj[v][0];
        vector<int> cand;
        for (int u = 1; u < n; u++) {
            if (!vis[u] && adj[v][u]) cand.push_back(u);
        }
        sort(cand.begin(), cand.end(), [&](int a, int b) {
            return g[a + 1].size() < g[b + 1].size();
        });
        for (int u : cand) {
            vis[u] = 1;
            path.push_back(u);
            if (dfs(u, cnt + 1)) return true;
            path.pop_back();
            vis[u] = 0;
        }
        return false;
    }

    bool run(vector<int>& cyc) {
        if (n > 20) {
            vis.assign(n, 0);
            path = {0};
            vis[0] = 1;
            if (!dfs(0, 1)) return false;
            cyc.clear();
            for (int x : path) cyc.push_back(x + 1);
            return true;
        }
        return runDP(cyc);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    Hamiltonian solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    vector<int> cyc;
    if (!solver.run(cyc)) {
        cout << "NO\n";
        return 0;
    }
    cout << "YES\n";
    for (size_t i = 0; i < cyc.size(); i++) cout << (i ? " " : "") << cyc[i];
    cout << '\n';
    return 0;
}
