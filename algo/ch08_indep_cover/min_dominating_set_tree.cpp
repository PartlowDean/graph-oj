#include <bits/stdc++.h>
using namespace std;

class TreeDominating {
public:
    static constexpr int INF = 1000000000;
    int n;
    vector<vector<int>> g;
    vector<array<int, 3>> dp;
    vector<int> par, chosen;

    explicit TreeDominating(int n) : n(n), g(n + 1), dp(n + 1), par(n + 1, 0) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void dfs(int u, int p) {
        par[u] = p;
        dp[u] = {1, INF, 0};
        int sum2 = 0, bestExtra = INF;
        bool hasChild = false;
        for (int v : g[u]) {
            if (v == p) continue;
            hasChild = true;
            dfs(v, u);
            dp[u][0] += min({dp[v][0], dp[v][1], dp[v][2]});
            int mn = min(dp[v][0], dp[v][1]);
            sum2 += mn;
            bestExtra = min(bestExtra, dp[v][0] - mn);
            if (dp[u][0] >= INF) dp[u][0] = INF;
        }
        dp[u][2] = min(sum2, INF);
        dp[u][1] = hasChild ? min(sum2 + bestExtra, INF) : INF;
    }

    void build(int u, int state) {
        if (state == 0) chosen.push_back(u);
        if (state == 0) {
            for (int v : g[u]) {
                if (v == par[u]) continue;
                int s = 0;
                if (dp[v][1] < dp[v][s]) s = 1;
                if (dp[v][2] < dp[v][s]) s = 2;
                build(v, s);
            }
        } else if (state == 1) {
            int best = -1, be = INF;
            for (int v : g[u]) {
                if (v == par[u]) continue;
                int mn = min(dp[v][0], dp[v][1]);
                int extra = dp[v][0] - mn;
                if (extra < be) {
                    be = extra;
                    best = v;
                }
            }
            for (int v : g[u]) {
                if (v == par[u]) continue;
                if (v == best) build(v, 0);
                else build(v, dp[v][0] <= dp[v][1] ? 0 : 1);
            }
        } else {
            for (int v : g[u]) {
                if (v == par[u]) continue;
                build(v, dp[v][0] <= dp[v][1] ? 0 : 1);
            }
        }
    }

    int run() {
        dfs(1, 0);
        int state = dp[1][0] <= dp[1][1] ? 0 : 1;
        chosen.clear();
        build(1, state);
        return dp[1][state];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    TreeDominating solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    int ans = solver.run();
    vector<int> res = solver.chosen;
    sort(res.begin(), res.end());
    cout << ans << '\n';
    for (size_t i = 0; i < res.size(); i++) cout << (i ? " " : "") << res[i];
    cout << '\n';
    return 0;
}
