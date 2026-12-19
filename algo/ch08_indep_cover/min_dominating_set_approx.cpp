#include <bits/stdc++.h>
using namespace std;

class DominatingSetApprox {
public:
    int n;
    vector<vector<int>> g;

    explicit DominatingSetApprox(int n) : n(n), g(n + 1) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> run() {
        vector<char> dominated(n + 1, 0), inSet(n + 1, 0);
        int cnt = 0;
        while (cnt < n) {
            int best = -1, bd = -1;
            for (int v = 1; v <= n; v++) {
                if (inSet[v] || dominated[v]) continue;
                int d = 0;
                for (int u : g[v]) {
                    if (!dominated[u]) d++;
                }
                if (d > bd) {
                    bd = d;
                    best = v;
                }
            }
            if (best == -1) {
                for (int v = 1; v <= n; v++) {
                    if (!dominated[v]) {
                        best = v;
                        break;
                    }
                }
            }
            inSet[best] = 1;
            if (!dominated[best]) {
                dominated[best] = 1;
                cnt++;
            }
            for (int u : g[best]) {
                if (!dominated[u]) {
                    dominated[u] = 1;
                    cnt++;
                }
            }
        }
        vector<int> res;
        for (int v = 1; v <= n; v++) {
            if (inSet[v]) res.push_back(v);
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    DominatingSetApprox solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    auto res = solver.run();
    cout << res.size() << '\n';
    for (size_t i = 0; i < res.size(); i++) cout << (i ? " " : "") << res[i];
    cout << '\n';
    return 0;
}
