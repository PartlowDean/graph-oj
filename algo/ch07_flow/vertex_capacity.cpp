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
    int n, m, s, t;
    if (!(cin >> n >> m >> s >> t)) return 0;
    vector<long long> cap(n + 1);
    for (int v = 1; v <= n; v++) cin >> cap[v];
    int N = 2 * n;
    Flow f(N);
    long long INF = (1LL << 60);
    for (int v = 1; v <= n; v++) {
        f.addEdge(v, v + n, (v == s || v == t) ? INF : cap[v]);
    }
    for (int i = 0; i < m; i++) {
        int u, v;
        long long c;
        cin >> u >> v >> c;
        f.addEdge(u + n, v, c);
    }
    cout << f.maxflow(s + n, t) << '\n';
    return 0;
}
