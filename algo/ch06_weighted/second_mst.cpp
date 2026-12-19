#include <bits/stdc++.h>
using namespace std;

class SecondMST {
public:
    struct Edge {
        int u, v, id;
        long long w;
    };
    int n;
    vector<Edge> edges;
    vector<vector<pair<int, int>>> tree;
    vector<char> inMST;

    explicit SecondMST(int n) : n(n), tree(n + 1) {}

    void addEdge(int u, int v, long long w) {
        edges.push_back({u, v, (int)edges.size(), w});
    }

    long long run() {
        vector<int> par(n + 1);
        iota(par.begin(), par.end(), 0);
        function<int(int)> find = [&](int x) {
            while (par[x] != x) {
                par[x] = par[par[x]];
                x = par[x];
            }
            return x;
        };
        vector<int> order(edges.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            if (edges[a].w != edges[b].w) return edges[a].w < edges[b].w;
            return a < b;
        });
        inMST.assign(edges.size(), 0);
        long long mst = 0;
        int cnt = 0;
        for (int id : order) {
            int a = find(edges[id].u), b = find(edges[id].v);
            if (a == b) continue;
            par[a] = b;
            inMST[id] = 1;
            mst += edges[id].w;
            tree[edges[id].u].push_back({edges[id].v, id});
            tree[edges[id].v].push_back({edges[id].u, id});
            cnt++;
        }
        if (cnt != n - 1) return -1;
        long long ans = LLONG_MAX;
        for (int id = 0; id < (int)edges.size(); id++) {
            if (inMST[id]) continue;
            int s = edges[id].u, t = edges[id].v;
            long long mx = LLONG_MIN;
            vector<int> pv(n + 1, -1), pe(n + 1, -1);
            queue<int> q;
            q.push(s);
            pv[s] = s;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (auto [v, eid] : tree[u]) {
                    if (pv[v] == -1) {
                        pv[v] = u;
                        pe[v] = eid;
                        q.push(v);
                    }
                }
            }
            for (int cur = t; cur != s; cur = pv[cur]) {
                if (pv[cur] == -1) return -1;
                mx = max(mx, edges[pe[cur]].w);
            }
            ans = min(ans, mst + edges[id].w - mx);
        }
        return ans == LLONG_MAX ? -1 : ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    SecondMST solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        solver.addEdge(u, v, w);
    }
    cout << solver.run() << '\n';
    return 0;
}
