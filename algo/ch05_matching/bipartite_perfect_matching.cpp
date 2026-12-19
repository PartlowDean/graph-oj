#include <bits/stdc++.h>
using namespace std;

class BipartitePerfect {
public:
    int nL, nR;
    vector<vector<int>> adj;
    vector<int> matchR, seen;

    BipartitePerfect(int nL, int nR) : nL(nL), nR(nR), adj(nL + 1), matchR(nR + 1, 0), seen(nR + 1, 0) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    bool kuhn(int u) {
        for (int v : adj[u]) {
            if (seen[v]) continue;
            seen[v] = 1;
            if (!matchR[v] || kuhn(matchR[v])) {
                matchR[v] = u;
                return true;
            }
        }
        return false;
    }

    bool run() {
        if (nL != nR) return false;
        int cnt = 0;
        for (int u = 1; u <= nL; u++) {
            fill(seen.begin(), seen.end(), 0);
            if (kuhn(u)) cnt++;
        }
        return cnt == nL;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int nL, nR, m;
    if (!(cin >> nL >> nR >> m)) return 0;
    BipartitePerfect solver(nL, nR);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    cout << (solver.run() ? "YES" : "NO") << '\n';
    return 0;
}
