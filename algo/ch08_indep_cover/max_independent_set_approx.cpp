#include <bits/stdc++.h>
using namespace std;

class IndependentSetApprox {
public:
    int n;
    vector<vector<int>> g;

    explicit IndependentSetApprox(int n) : n(n), g(n + 1) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> run() {
        vector<char> alive(n + 1, 1), inSet(n + 1, 0);
        int remaining = n;
        while (remaining > 0) {
            int best = -1, bd = INT_MAX;
            for (int v = 1; v <= n; v++) {
                if (!alive[v]) continue;
                int d = 0;
                for (int u : g[v]) {
                    if (alive[u]) d++;
                }
                if (d < bd) {
                    bd = d;
                    best = v;
                }
            }
            inSet[best] = 1;
            vector<int> kill{best};
            for (int u : g[best]) {
                if (alive[u]) kill.push_back(u);
            }
            for (int u : kill) {
                if (alive[u]) {
                    alive[u] = 0;
                    remaining--;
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
    IndependentSetApprox solver(n);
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
