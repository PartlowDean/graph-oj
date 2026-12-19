#include <bits/stdc++.h>
using namespace std;

class KM {
public:
    int n;
    long long maxW = LLONG_MIN;
    vector<vector<long long>> w;
    vector<vector<char>> has;
    static constexpr long long BIG = (1LL << 50);
    static constexpr long long INF = (1LL << 62);

    explicit KM(int n) : n(n), w(n + 1, vector<long long>(n + 1, 0)), has(n + 1, vector<char>(n + 1, 0)) {}

    void addEdge(int u, int v, long long val) {
        if (!has[u][v] || val > w[u][v]) {
            has[u][v] = 1;
            w[u][v] = val;
        }
        maxW = max(maxW, w[u][v]);
    }

    bool run(long long& weight, vector<pair<int, int>>& pairs) {
        vector<vector<long long>> a(n + 1, vector<long long>(n + 1, BIG));
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (has[i][j]) a[i][j] = maxW - w[i][j];
            }
        }
        vector<long long> u(n + 1, 0), v(n + 1, 0);
        vector<int> p(n + 1, 0), way(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            p[0] = i;
            int j0 = 0;
            vector<long long> minv(n + 1, INF);
            vector<char> used(n + 1, 0);
            do {
                used[j0] = 1;
                int i0 = p[j0], j1 = 0;
                long long delta = INF;
                for (int j = 1; j <= n; j++) {
                    if (used[j]) continue;
                    long long cur = a[i0][j] - u[i0] - v[j];
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
                for (int j = 0; j <= n; j++) {
                    if (used[j]) {
                        u[p[j]] += delta;
                        v[j] -= delta;
                    } else {
                        minv[j] -= delta;
                    }
                }
                j0 = j1;
            } while (p[j0] != 0);
            do {
                int j1 = way[j0];
                p[j0] = p[j1];
                j0 = j1;
            } while (j0);
        }
        pairs.clear();
        weight = 0;
        for (int j = 1; j <= n; j++) {
            int i = p[j];
            if (i == 0 || !has[i][j]) return false;
            pairs.push_back({i, j});
            weight += w[i][j];
        }
        sort(pairs.begin(), pairs.end());
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    KM solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        long long val;
        cin >> u >> v >> val;
        solver.addEdge(u, v, val);
    }
    long long weight;
    vector<pair<int, int>> pairs;
    if (!solver.run(weight, pairs)) {
        cout << "NO PERFECT MATCHING\n";
        return 0;
    }
    cout << weight << '\n';
    for (auto [u, v] : pairs) cout << u << ' ' << v << '\n';
    return 0;
}
