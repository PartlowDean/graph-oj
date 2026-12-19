#include <bits/stdc++.h>
using namespace std;

class ChinesePostman {
public:
    static constexpr long long INF = (1LL << 62);
    int n, m;
    vector<array<long long, 3>> edges;
    vector<vector<long long>> dist;
    vector<vector<int>> nxt;
    vector<vector<pair<int, int>>> mult;

    explicit ChinesePostman(int n)
        : n(n), m(0), dist(n + 1, vector<long long>(n + 1, INF)), nxt(n + 1, vector<int>(n + 1, 0)), mult(n + 1) {
        for (int i = 1; i <= n; i++) dist[i][i] = 0;
    }

    void addEdge(int u, int v, long long w) {
        edges.push_back({u, v, w});
        if (w < dist[u][v]) {
            dist[u][v] = dist[v][u] = w;
            nxt[u][v] = v;
            nxt[v][u] = u;
        }
        m++;
    }

    void addMulti(int u, int v) {
        int id = (int)multEdges.size();
        multEdges.push_back({u, v});
        mult[u].push_back({v, id});
        mult[v].push_back({u, id});
    }

    vector<pair<int, int>> multEdges;

    pair<long long, vector<int>> run() {
        for (int k = 1; k <= n; k++) {
            for (int i = 1; i <= n; i++) {
                if (dist[i][k] == INF) continue;
                for (int j = 1; j <= n; j++) {
                    if (dist[k][j] == INF) continue;
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        nxt[i][j] = nxt[i][k];
                    }
                }
            }
        }
        vector<long long> deg(n + 1, 0);
        long long total = 0;
        for (auto& e : edges) {
            int u = e[0], v = e[1];
            long long w = e[2];
            deg[u]++;
            deg[v]++;
            total += w;
            addMulti(u, v);
        }
        vector<int> odd;
        for (int v = 1; v <= n; v++) {
            if (deg[v] % 2) odd.push_back(v);
        }
        if (m == 0) return {0, {1}};
        int t = odd.size();
        if (t > 0) {
            int full = 1 << t;
            vector<long long> dp(full, INF);
            vector<int> choice(full, -1);
            dp[0] = 0;
            for (int mask = 1; mask < full; mask++) {
                if (__builtin_popcount(mask) % 2) continue;
                int i = __builtin_ctz(mask);
                int rest = mask ^ (1 << i);
                for (int j = 0; j < t; j++) {
                    if (!(rest & (1 << j))) continue;
                    long long c = dist[odd[i]][odd[j]] + dp[rest ^ (1 << j)];
                    if (c < dp[mask]) {
                        dp[mask] = c;
                        choice[mask] = j;
                    }
                }
            }
            total += dp[full - 1];
            int mask = full - 1;
            while (mask) {
                int i = __builtin_ctz(mask);
                int j = choice[mask];
                int a = odd[i], b = odd[j];
                while (a != b) {
                    int c = nxt[a][b];
                    addMulti(a, c);
                    a = c;
                }
                mask ^= (1 << i) | (1 << j);
            }
        }
        int start = 1;
        for (int v = 1; v <= n; v++) {
            if (!mult[v].empty()) {
                start = v;
                break;
            }
        }
        vector<int> it(n + 1, 0), used(multEdges.size(), 0), st, res;
        st.push_back(start);
        while (!st.empty()) {
            int u = st.back();
            while (it[u] < (int)mult[u].size() && used[mult[u][it[u]].second]) it[u]++;
            if (it[u] < (int)mult[u].size()) {
                auto [v, id] = mult[u][it[u]++];
                used[id] = 1;
                st.push_back(v);
            } else {
                res.push_back(u);
                st.pop_back();
            }
        }
        reverse(res.begin(), res.end());
        return {total, res};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    ChinesePostman solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        solver.addEdge(u, v, w);
    }
    auto [total, tour] = solver.run();
    cout << total << '\n';
    cout << tour.size() << '\n';
    for (size_t i = 0; i < tour.size(); i++) cout << (i ? " " : "") << tour[i];
    cout << '\n';
    return 0;
}
