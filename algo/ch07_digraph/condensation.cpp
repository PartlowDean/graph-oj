#include <bits/stdc++.h>
using namespace std;

class Condensation {
public:
    int n;
    vector<vector<int>> g, rg;
    vector<pair<int, int>> edges;

    explicit Condensation(int n) : n(n), g(n + 1), rg(n + 1) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        rg[v].push_back(u);
        edges.push_back({u, v});
    }

    vector<vector<int>> scc() {
        vector<char> vis(n + 1, 0);
        vector<int> order;
        for (int s = 1; s <= n; s++) {
            if (vis[s]) continue;
            vector<pair<int, int>> st;
            vis[s] = 1;
            st.push_back({s, 0});
            while (!st.empty()) {
                int u = st.back().first;
                int& i = st.back().second;
                if (i < (int)g[u].size()) {
                    int v = g[u][i++];
                    if (!vis[v]) {
                        vis[v] = 1;
                        st.push_back({v, 0});
                    }
                } else {
                    order.push_back(u);
                    st.pop_back();
                }
            }
        }
        vector<int> cid(n + 1, 0);
        vector<vector<int>> comps;
        for (int i = n - 1; i >= 0; i--) {
            int s = order[i];
            if (cid[s]) continue;
            int id = (int)comps.size();
            vector<int> comp;
            vector<int> st{s};
            cid[s] = id + 1;
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();
                comp.push_back(u);
                for (int v : rg[u]) {
                    if (!cid[v]) {
                        cid[v] = id + 1;
                        st.push_back(v);
                    }
                }
            }
            sort(comp.begin(), comp.end());
            comps.push_back(comp);
        }
        return comps;
    }

    void run(int& k, vector<pair<int, int>>& dagEdges, int& longest) {
        auto comps = scc();
        k = comps.size();
        sort(comps.begin(), comps.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });
        vector<int> cid(n + 1, 0);
        for (int i = 0; i < k; i++) {
            for (int v : comps[i]) cid[v] = i + 1;
        }
        set<pair<int, int>> seen;
        for (auto [u, v] : edges) {
            if (cid[u] != cid[v]) seen.insert({cid[u], cid[v]});
        }
        dagEdges.assign(seen.begin(), seen.end());
        vector<vector<int>> dag(k + 1);
        vector<int> indeg(k + 1, 0);
        for (auto [u, v] : dagEdges) {
            dag[u].push_back(v);
            indeg[v]++;
        }
        queue<int> q;
        for (int i = 1; i <= k; i++) {
            if (!indeg[i]) q.push(i);
        }
        vector<int> dp(k + 1, 1);
        longest = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            longest = max(longest, dp[u]);
            for (int v : dag[u]) {
                dp[v] = max(dp[v], dp[u] + 1);
                if (--indeg[v] == 0) q.push(v);
            }
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    Condensation solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    int k, longest;
    vector<pair<int, int>> dagEdges;
    solver.run(k, dagEdges, longest);
    cout << k << '\n';
    cout << dagEdges.size() << '\n';
    for (auto [u, v] : dagEdges) cout << u << ' ' << v << '\n';
    cout << longest << '\n';
    return 0;
}
