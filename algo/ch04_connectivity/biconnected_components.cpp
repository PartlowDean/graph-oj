#include <bits/stdc++.h>
using namespace std;

class BCC {
public:
    int n;
    vector<pair<int, int>> edges;
    vector<vector<pair<int, int>>> adj;
    vector<int> dfn, low, stk;
    int timer = 0;
    vector<vector<int>> comps;

    explicit BCC(int n) : n(n), adj(n + 1), dfn(n + 1, 0), low(n + 1, 0) {}

    void addEdge(int u, int v) {
        int id = (int)edges.size();
        edges.push_back({u, v});
        adj[u].push_back({v, id});
        adj[v].push_back({u, id});
    }

    void dfs(int u, int peid) {
        dfn[u] = low[u] = ++timer;
        for (auto [v, id] : adj[u]) {
            if (id == peid) continue;
            if (!dfn[v]) {
                stk.push_back(id);
                dfs(v, id);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    vector<int> comp;
                    while (true) {
                        int e = stk.back();
                        stk.pop_back();
                        comp.push_back(edges[e].first);
                        comp.push_back(edges[e].second);
                        if (e == id) break;
                    }
                    sort(comp.begin(), comp.end());
                    comp.erase(unique(comp.begin(), comp.end()), comp.end());
                    comps.push_back(comp);
                }
            } else if (dfn[v] < dfn[u]) {
                stk.push_back(id);
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    vector<vector<int>> run() {
        for (int s = 1; s <= n; s++) {
            if (!dfn[s]) dfs(s, -1);
        }
        vector<char> hasEdge(n + 1, 0);
        for (auto [u, v] : edges) hasEdge[u] = hasEdge[v] = 1;
        for (int v = 1; v <= n; v++) {
            if (!hasEdge[v]) comps.push_back({v});
        }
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
    BCC solver(n);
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
