#include <bits/stdc++.h>
using namespace std;

class MSF {
public:
    struct Edge {
        int u, v;
        long long w;
    };
    int n;
    vector<int> dsu;
    vector<Edge> edges;

    explicit MSF(int n) : n(n), dsu(n + 1) {
        iota(dsu.begin(), dsu.end(), 0);
    }

    void addEdge(int u, int v, long long w) {
        edges.push_back({u, v, w});
    }

    int find(int x) {
        while (dsu[x] != x) {
            dsu[x] = dsu[dsu[x]];
            x = dsu[x];
        }
        return x;
    }

    pair<long long, vector<Edge>> run() {
        sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
            if (a.w != b.w) return a.w < b.w;
            if (a.u != b.u) return a.u < b.u;
            return a.v < b.v;
        });
        long long total = 0;
        vector<Edge> res;
        for (auto& e : edges) {
            int a = find(e.u), b = find(e.v);
            if (a == b) continue;
            dsu[a] = b;
            total += e.w;
            res.push_back(e);
        }
        return {total, res};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    MSF solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        solver.addEdge(u, v, w);
    }
    auto [total, res] = solver.run();
    cout << total << '\n';
    for (auto& e : res) cout << e.u << ' ' << e.v << ' ' << e.w << '\n';
    return 0;
}
