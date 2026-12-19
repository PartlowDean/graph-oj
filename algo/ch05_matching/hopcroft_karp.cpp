#include <bits/stdc++.h>
using namespace std;

class HopcroftKarp {
public:
    int nL, nR;
    vector<vector<int>> adj;
    vector<int> matchL, matchR, dist;

    HopcroftKarp(int nL, int nR) : nL(nL), nR(nR), adj(nL + 1), matchL(nL + 1, 0), matchR(nR + 1, 0), dist(nL + 1, 0) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    bool bfs() {
        queue<int> q;
        bool found = false;
        for (int u = 1; u <= nL; u++) {
            if (!matchL[u]) {
                dist[u] = 0;
                q.push(u);
            } else {
                dist[u] = -1;
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                int nu = matchR[v];
                if (!nu) {
                    found = true;
                } else if (dist[nu] == -1) {
                    dist[nu] = dist[u] + 1;
                    q.push(nu);
                }
            }
        }
        return found;
    }

    bool dfs(int u) {
        for (int v : adj[u]) {
            int nu = matchR[v];
            if (!nu || (dist[nu] == dist[u] + 1 && dfs(nu))) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        dist[u] = -1;
        return false;
    }

    int run() {
        int res = 0;
        while (bfs()) {
            for (int u = 1; u <= nL; u++) {
                if (!matchL[u] && dfs(u)) res++;
            }
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int nL, nR, m;
    if (!(cin >> nL >> nR >> m)) return 0;
    HopcroftKarp solver(nL, nR);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    int k = solver.run();
    cout << k << '\n';
    for (int u = 1; u <= nL; u++) {
        if (solver.matchL[u]) cout << u << ' ' << solver.matchL[u] << '\n';
    }
    return 0;
}
