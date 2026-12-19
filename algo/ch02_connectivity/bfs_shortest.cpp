#include <bits/stdc++.h>
using namespace std;

class BFSShortest {
public:
    int n;
    vector<vector<int>> g;

    explicit BFSShortest(int n) : n(n), g(n + 1) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void run(const vector<int>& src, vector<int>& dist, vector<int>& par) {
        dist.assign(n + 1, -1);
        par.assign(n + 1, 0);
        queue<int> q;
        for (int s : src) {
            if (dist[s] == -1) {
                dist[s] = 0;
                q.push(s);
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : g[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    par[v] = u;
                    q.push(v);
                }
            }
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    if (!(cin >> n >> m >> k)) return 0;
    BFSShortest solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    vector<int> src(k);
    for (int i = 0; i < k; i++) cin >> src[i];
    vector<int> dist, par;
    solver.run(src, dist, par);
    for (int v = 1; v <= n; v++) cout << (v > 1 ? " " : "") << dist[v];
    cout << '\n';
    for (int v = 1; v <= n; v++) cout << (v > 1 ? " " : "") << par[v];
    cout << '\n';
    return 0;
}
