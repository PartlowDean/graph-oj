#include <bits/stdc++.h>
using namespace std;

class MaxFlowEK {
public:
    struct Edge {
        int to;
        long long cap;
        int rev;
    };
    int n;
    vector<vector<Edge>> g;

    explicit MaxFlowEK(int n) : n(n), g(n + 1) {}

    void addEdge(int u, int v, long long c) {
        Edge a{v, c, (int)g[v].size()};
        Edge b{u, 0, (int)g[u].size()};
        g[u].push_back(a);
        g[v].push_back(b);
    }

    long long maxflow(int s, int t) {
        long long flow = 0;
        while (true) {
            vector<int> pv(n + 1, -1), pe(n + 1, -1);
            queue<int> q;
            q.push(s);
            pv[s] = s;
            while (!q.empty() && pv[t] == -1) {
                int u = q.front();
                q.pop();
                for (int i = 0; i < (int)g[u].size(); i++) {
                    auto& e = g[u][i];
                    if (e.cap > 0 && pv[e.to] == -1) {
                        pv[e.to] = u;
                        pe[e.to] = i;
                        q.push(e.to);
                    }
                }
            }
            if (pv[t] == -1) break;
            long long add = LLONG_MAX;
            for (int v = t; v != s; v = pv[v]) add = min(add, g[pv[v]][pe[v]].cap);
            for (int v = t; v != s; v = pv[v]) {
                auto& e = g[pv[v]][pe[v]];
                e.cap -= add;
                g[v][e.rev].cap += add;
            }
            flow += add;
        }
        return flow;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<pair<int, int>> edges;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        edges.push_back({u, v});
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    if (n <= 1) {
        cout << "0 0\n";
        return 0;
    }
    vector<char> vis(n + 1, 0);
    queue<int> q;
    q.push(1);
    vis[1] = 1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (!vis[v]) {
                vis[v] = 1;
                q.push(v);
            }
        }
    }
    for (int v = 1; v <= n; v++) {
        if (!vis[v]) {
            cout << "0 0\n";
            return 0;
        }
    }
    vector<vector<char>> mat(n + 1, vector<char>(n + 1, 0));
    for (auto [u, v] : edges) mat[u][v] = mat[v][u] = 1;
    bool complete = true;
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (!mat[i][j]) complete = false;
        }
    }
    long long lambda = n;
    for (int t = 2; t <= n; t++) {
        MaxFlowEK mf(n);
        for (auto [u, v] : edges) {
            mf.addEdge(u, v, 1);
            mf.addEdge(v, u, 1);
        }
        lambda = min(lambda, mf.maxflow(1, t));
    }
    long long kappa;
    if (complete) {
        kappa = n - 1;
    } else {
        kappa = n;
        int INF = n + 1;
        for (int s = 1; s <= n; s++) {
            for (int t = s + 1; t <= n; t++) {
                if (mat[s][t]) continue;
                MaxFlowEK mf(2 * n + 2);
                for (int v = 1; v <= n; v++) {
                    mf.addEdge(v, v + n, (v == s || v == t) ? INF : 1);
                }
                for (auto [u, v] : edges) {
                    mf.addEdge(u + n, v, INF);
                    mf.addEdge(v + n, u, INF);
                }
                kappa = min(kappa, mf.maxflow(s + n, t));
            }
        }
    }
    cout << lambda << ' ' << kappa << '\n';
    return 0;
}
