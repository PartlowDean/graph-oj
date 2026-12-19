#include <bits/stdc++.h>
using namespace std;

class Chromatic {
public:
    int n;
    vector<vector<int>> g;
    vector<int> col, bestCol;
    int best;

    explicit Chromatic(int n) : n(n), g(n + 1), col(n + 1, 0), bestCol(n + 1, 0), best(n + 2) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    bool canColor(int v, int c) {
        for (int u : g[v]) {
            if (col[u] == c) return false;
        }
        return true;
    }

    int greedy() {
        vector<int> c(n + 1, 0);
        int k = 0;
        for (int v = 1; v <= n; v++) {
            vector<char> used(n + 2, 0);
            for (int u : g[v]) {
                if (c[u]) used[c[u]] = 1;
            }
            int x = 1;
            while (used[x]) x++;
            c[v] = x;
            k = max(k, x);
        }
        return k;
    }

    void dfs(int colored, int used) {
        if (used >= best) return;
        if (colored == n) {
            best = used;
            bestCol = col;
            return;
        }
        int v = -1, sat = -1, deg = -1;
        for (int x = 1; x <= n; x++) {
            if (col[x]) continue;
            vector<char> seen(n + 2, 0);
            int s = 0;
            for (int u : g[x]) {
                if (col[u] && !seen[col[u]]) {
                    seen[col[u]] = 1;
                    s++;
                }
            }
            if (s > sat || (s == sat && (int)g[x].size() > deg)) {
                sat = s;
                deg = g[x].size();
                v = x;
            }
        }
        for (int c = 1; c <= used; c++) {
            if (canColor(v, c)) {
                col[v] = c;
                dfs(colored + 1, used);
                col[v] = 0;
            }
        }
        if (used + 1 < best) {
            col[v] = used + 1;
            dfs(colored + 1, used + 1);
            col[v] = 0;
        }
    }

    int run() {
        int g0 = greedy();
        best = g0 + 1;
        vector<int> c(n + 1, 0);
        for (int v = 1; v <= n; v++) {
            vector<char> used(n + 2, 0);
            for (int u : g[v]) {
                if (c[u]) used[c[u]] = 1;
            }
            int x = 1;
            while (used[x]) x++;
            c[v] = x;
        }
        bestCol = c;
        dfs(0, 0);
        return best;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    Chromatic solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    int ans = solver.run();
    cout << ans << '\n';
    for (int v = 1; v <= n; v++) cout << (v > 1 ? " " : "") << solver.bestCol[v];
    cout << '\n';
    return 0;
}
