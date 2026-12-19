#include <bits/stdc++.h>
using namespace std;

class Flow {
public:
    struct Edge {
        int to;
        long long cap;
        int rev;
    };
    int n;
    vector<vector<Edge>> g;

    explicit Flow(int n) : n(n), g(n + 1) {}

    int addEdge(int u, int v, long long c) {
        int idx = (int)g[u].size();
        Edge a{v, c, (int)g[v].size()};
        Edge b{u, 0, idx};
        g[u].push_back(a);
        g[v].push_back(b);
        return idx;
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
    int nL, nR, m;
    if (!(cin >> nL >> nR >> m)) return 0;
    int s = nL + nR + 1, t = nL + nR + 2;
    Flow f(nL + nR + 2);
    for (int u = 1; u <= nL; u++) f.addEdge(s, u, 1);
    for (int v = 1; v <= nR; v++) f.addEdge(nL + v, t, 1);
    struct E {
        int u, v, idx;
    };
    vector<E> es;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        int idx = f.addEdge(u, nL + v, 1);
        es.push_back({u, v, idx});
    }
    long long k = f.maxflow(s, t);
    vector<pair<int, int>> pairs;
    for (auto& e : es) {
        if (f.g[e.u][e.idx].cap == 0) pairs.push_back({e.u, e.v});
    }
    sort(pairs.begin(), pairs.end());
    cout << k << '\n';
    for (auto [u, v] : pairs) cout << u << ' ' << v << '\n';
    return 0;
}
