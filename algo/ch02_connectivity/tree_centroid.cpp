#include <bits/stdc++.h>
using namespace std;

class TreeCentroid {
public:
    int n;
    vector<vector<int>> g;

    explicit TreeCentroid(int n) : n(n), g(n + 1) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> run() {
        vector<int> par(n + 1, -1), order, sz(n + 1, 1);
        vector<int> st{1};
        par[1] = 0;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            order.push_back(u);
            for (int v : g[u]) {
                if (v == par[u]) continue;
                par[v] = u;
                st.push_back(v);
            }
        }
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int u = order[i];
            if (par[u] != 0) sz[par[u]] += sz[u];
        }
        vector<int> res;
        for (int u = 1; u <= n; u++) {
            int mx = n - sz[u];
            for (int v : g[u]) {
                if (v == par[u]) continue;
                mx = max(mx, sz[v]);
            }
            if (mx <= n / 2) res.push_back(u);
        }
        sort(res.begin(), res.end());
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    TreeCentroid solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    vector<int> res = solver.run();
    cout << res.size() << '\n';
    for (size_t i = 0; i < res.size(); i++) cout << (i ? " " : "") << res[i];
    cout << '\n';
    return 0;
}
