#include <bits/stdc++.h>
using namespace std;

class BlockCutTree {
public:
    int n;
    vector<pair<int, int>> edges;
    vector<vector<pair<int, int>>> adj;
    vector<int> dfn, low, stk;
    int timer = 0;
    vector<vector<int>> blocks;

    explicit BlockCutTree(int n) : n(n), adj(n + 1), dfn(n + 1, 0), low(n + 1, 0) {}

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
                    vector<int> b;
                    while (true) {
                        int e = stk.back();
                        stk.pop_back();
                        b.push_back(edges[e].first);
                        b.push_back(edges[e].second);
                        if (e == id) break;
                    }
                    sort(b.begin(), b.end());
                    b.erase(unique(b.begin(), b.end()), b.end());
                    blocks.push_back(b);
                }
            } else if (dfn[v] < dfn[u]) {
                stk.push_back(id);
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    void run() {
        for (int s = 1; s <= n; s++) {
            if (!dfn[s]) dfs(s, -1);
        }
        vector<char> hasEdge(n + 1, 0);
        for (auto [u, v] : edges) hasEdge[u] = hasEdge[v] = 1;
        for (int v = 1; v <= n; v++) {
            if (!hasEdge[v]) blocks.push_back({v});
        }
        sort(blocks.begin(), blocks.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    BlockCutTree solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    solver.run();
    auto& blocks = solver.blocks;
    cout << blocks.size() << '\n';
    for (auto& b : blocks) {
        for (size_t i = 0; i < b.size(); i++) cout << (i ? " " : "") << b[i];
        cout << '\n';
    }
    vector<vector<int>> belong(n + 1);
    for (int i = 0; i < (int)blocks.size(); i++) {
        for (int v : blocks[i]) belong[v].push_back(i + 1);
    }
    vector<int> cuts;
    for (int v = 1; v <= n; v++) {
        if (belong[v].size() >= 2) cuts.push_back(v);
    }
    cout << cuts.size() << '\n';
    for (int v : cuts) {
        cout << v;
        for (int b : belong[v]) cout << ' ' << b;
        cout << '\n';
    }
    return 0;
}
