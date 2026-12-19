#include <bits/stdc++.h>
using namespace std;

class Konig {
public:
    int nL, nR;
    vector<vector<int>> adj;
    vector<int> mL, mR, seen;

    Konig(int nL, int nR) : nL(nL), nR(nR), adj(nL + 1), mL(nL + 1, 0), mR(nR + 1, 0) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    bool kuhn(int u) {
        for (int v : adj[u]) {
            if (seen[v]) continue;
            seen[v] = 1;
            if (!mR[v] || kuhn(mR[v])) {
                mR[v] = u;
                mL[u] = v;
                return true;
            }
        }
        return false;
    }

    int maxMatching() {
        int cnt = 0;
        for (int u = 1; u <= nL; u++) {
            seen.assign(nR + 1, 0);
            if (kuhn(u)) cnt++;
        }
        return cnt;
    }

    vector<pair<int, int>> minVertexCover() {
        vector<char> zL(nL + 1, 0), zR(nR + 1, 0);
        queue<int> q;
        for (int u = 1; u <= nL; u++) {
            if (!mL[u]) {
                zL[u] = 1;
                q.push(u);
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (mL[u] == v) continue;
                if (!zR[v]) {
                    zR[v] = 1;
                    if (mR[v] && !zL[mR[v]]) {
                        zL[mR[v]] = 1;
                        q.push(mR[v]);
                    }
                }
            }
        }
        vector<pair<int, int>> cover;
        for (int u = 1; u <= nL; u++) {
            if (!zL[u]) cover.push_back({0, u});
        }
        for (int v = 1; v <= nR; v++) {
            if (zR[v]) cover.push_back({1, v});
        }
        return cover;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int nL, nR, m;
    if (!(cin >> nL >> nR >> m)) return 0;
    Konig solver(nL, nR);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    int k = solver.maxMatching();
    auto cover = solver.minVertexCover();
    cout << k << '\n';
    for (auto [side, v] : cover) {
        cout << (side == 0 ? 'L' : 'R') << ' ' << v << '\n';
    }
    return 0;
}
