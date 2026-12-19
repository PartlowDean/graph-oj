#include <bits/stdc++.h>
using namespace std;

class BridgeCC {
public:
    int n;
    vector<pair<int, int>> edges;
    vector<vector<pair<int, int>>> adj;
    vector<int> dfn, low;
    vector<char> isBridge;
    int timer = 0;
    vector<int> dsu;

    explicit BridgeCC(int n) : n(n), adj(n + 1), dfn(n + 1, 0), low(n + 1, 0), dsu(n + 1) {
        iota(dsu.begin(), dsu.end(), 0);
    }

    void addEdge(int u, int v) {
        int id = (int)edges.size();
        edges.push_back({u, v});
        adj[u].push_back({v, id});
        adj[v].push_back({u, id});
    }

    int find(int x) {
        while (dsu[x] != x) {
            dsu[x] = dsu[dsu[x]];
            x = dsu[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) dsu[a] = b;
    }

    void dfs(int u, int peid) {
        dfn[u] = low[u] = ++timer;
        for (auto [v, id] : adj[u]) {
            if (id == peid) continue;
            if (!dfn[v]) {
                dfs(v, id);
                low[u] = min(low[u], low[v]);
                if (low[v] > dfn[u]) {
                    isBridge[id] = 1;
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    vector<vector<int>> run() {
        isBridge.assign(edges.size(), 0);
        for (int s = 1; s <= n; s++) {
            if (!dfn[s]) dfs(s, -1);
        }
        for (int id = 0; id < (int)edges.size(); id++) {
            if (!isBridge[id]) unite(edges[id].first, edges[id].second);
        }
        map<int, vector<int>> mp;
        for (int v = 1; v <= n; v++) mp[find(v)].push_back(v);
        vector<vector<int>> comps;
        for (auto& [k, v] : mp) comps.push_back(v);
        sort(comps.begin(), comps.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });
        return comps;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    BridgeCC solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    auto comps = solver.run();
    cout << comps.size() << '\n';
    for (auto& c : comps) {
        for (size_t i = 0; i < c.size(); i++) cout << (i ? " " : "") << c[i];
        cout << '\n';
    }
    return 0;
}
