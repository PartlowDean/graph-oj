#include <bits/stdc++.h>
using namespace std;

class GreedyColoring {
public:
    int n, m, mode;
    vector<vector<int>> g;
    vector<int> col;

    GreedyColoring(int n, int m, int mode) : n(n), m(m), mode(mode), g(n + 1), col(n + 1, 0) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int assign(int v, const vector<int>& orderIndex) {
        vector<char> used(n + 2, 0);
        for (int u : g[v]) {
            if (col[u]) used[col[u]] = 1;
        }
        for (int c = 1; c <= n + 1; c++) {
            if (!used[c]) return c;
        }
        return 1;
    }

    int run() {
        int k = 0;
        if (mode == 0) {
            for (int v = 1; v <= n; v++) {
                col[v] = assign(v, {});
                k = max(k, col[v]);
            }
        } else if (mode == 1) {
            vector<int> order(n);
            iota(order.begin(), order.end(), 1);
            sort(order.begin(), order.end(), [&](int a, int b) {
                if (g[a].size() != g[b].size()) return g[a].size() > g[b].size();
                return a < b;
            });
            for (int v : order) {
                col[v] = assign(v, {});
                k = max(k, col[v]);
            }
        } else {
            int colored = 0;
            while (colored < n) {
                int best = -1, sat = -1, deg = -1;
                for (int v = 1; v <= n; v++) {
                    if (col[v]) continue;
                    vector<char> seen(n + 2, 0);
                    int s = 0;
                    for (int u : g[v]) {
                        if (col[u] && !seen[col[u]]) {
                            seen[col[u]] = 1;
                            s++;
                        }
                    }
                    if (s > sat || (s == sat && (int)g[v].size() > deg) ||
                        (s == sat && (int)g[v].size() == deg && (best == -1 || v < best))) {
                        sat = s;
                        deg = g[v].size();
                        best = v;
                    }
                }
                col[best] = assign(best, {});
                k = max(k, col[best]);
                colored++;
            }
        }
        return k;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, mode;
    if (!(cin >> n >> m >> mode)) return 0;
    GreedyColoring solver(n, m, mode);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    int k = solver.run();
    cout << k << '\n';
    for (int v = 1; v <= n; v++) cout << (v > 1 ? " " : "") << solver.col[v];
    cout << '\n';
    return 0;
}
