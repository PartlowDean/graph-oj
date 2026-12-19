#include <bits/stdc++.h>
using namespace std;

class MCMF {
public:
    struct Edge {
        int to, rev;
        long long cap, cost;
    };
    int n;
    vector<vector<Edge>> g;

    explicit MCMF(int n) : n(n), g(n + 1) {}

    int addEdge(int u, int v, long long cap, long long cost) {
        int idx = (int)g[u].size();
        Edge a{v, (int)g[v].size(), cap, cost};
        Edge b{u, (int)g[u].size(), 0, -cost};
        g[u].push_back(a);
        g[v].push_back(b);
        return idx;
    }

    pair<long long, long long> minCostMaxFlow(int s, int t) {
        long long flow = 0, cost = 0;
        const long long INF = (1LL << 60);
        vector<long long> dist(n + 1);
        vector<int> pv(n + 1), pe(n + 1);
        vector<char> inq(n + 1);
        while (true) {
            fill(dist.begin(), dist.end(), INF);
            fill(pv.begin(), pv.end(), -1);
            fill(inq.begin(), inq.end(), 0);
            queue<int> q;
            dist[s] = 0;
            q.push(s);
            inq[s] = 1;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                inq[u] = 0;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    auto& e = g[u][i];
                    if (e.cap > 0 && dist[e.to] > dist[u] + e.cost) {
                        dist[e.to] = dist[u] + e.cost;
                        pv[e.to] = u;
                        pe[e.to] = i;
                        if (!inq[e.to]) {
                            inq[e.to] = 1;
                            q.push(e.to);
                        }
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
            cost += dist[t] * add;
        }
        return {flow, cost};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    struct E {
        int u, v, idx;
        long long w;
    };
    vector<E> edges;
    vector<long long> in(n + 1, 0), out(n + 1, 0);
    long long total = 0;
    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        edges.push_back({u, v, 0, w});
        out[u]++;
        in[v]++;
        total += w;
    }
    if (m == 0) {
        cout << "0\n1\n1\n";
        return 0;
    }
    int S = n + 1, T = n + 2;
    MCMF mf(n + 2);
    long long need = 0;
    for (int v = 1; v <= n; v++) {
        if (in[v] > out[v]) {
            mf.addEdge(S, v, in[v] - out[v], 0);
            need += in[v] - out[v];
        } else if (out[v] > in[v]) {
            mf.addEdge(v, T, out[v] - in[v], 0);
        }
    }
    const long long INF_CAP = (1LL << 50);
    for (int i = 0; i < m; i++) {
        edges[i].idx = mf.addEdge(edges[i].u, edges[i].v, INF_CAP, edges[i].w);
    }
    auto [flow, cost] = mf.minCostMaxFlow(S, T);
    if (flow != need) {
        cout << "NONE\n";
        return 0;
    }
    total += cost;
    vector<pair<int, int>> mult;
    vector<vector<pair<int, int>>> adj(n + 1);
    auto addMult = [&](int u, int v) {
        int id = (int)mult.size();
        mult.push_back({u, v});
        adj[u].push_back({v, id});
    };
    for (int i = 0; i < m; i++) {
        addMult(edges[i].u, edges[i].v);
        long long used = INF_CAP - mf.g[edges[i].u][edges[i].idx].cap;
        for (long long k = 0; k < used; k++) addMult(edges[i].u, edges[i].v);
    }
    for (int v = 1; v <= n; v++) sort(adj[v].begin(), adj[v].end());
    int start = 1;
    for (int v = 1; v <= n; v++) {
        if (!adj[v].empty()) {
            start = v;
            break;
        }
    }
    vector<int> it(n + 1, 0), used(mult.size(), 0), st, tour;
    st.push_back(start);
    while (!st.empty()) {
        int u = st.back();
        while (it[u] < (int)adj[u].size() && used[adj[u][it[u]].second]) it[u]++;
        if (it[u] < (int)adj[u].size()) {
            auto [v, id] = adj[u][it[u]++];
            used[id] = 1;
            st.push_back(v);
        } else {
            tour.push_back(u);
            st.pop_back();
        }
    }
    reverse(tour.begin(), tour.end());
    if (tour.size() != mult.size() + 1) {
        cout << "NONE\n";
        return 0;
    }
    cout << total << '\n';
    cout << tour.size() << '\n';
    for (size_t i = 0; i < tour.size(); i++) cout << (i ? " " : "") << tour[i];
    cout << '\n';
    return 0;
}
