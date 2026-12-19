#include <bits/stdc++.h>
using namespace std;

class Kosaraju {
public:
    int n;
    vector<vector<int>> g, rg;

    explicit Kosaraju(int n) : n(n), g(n + 1), rg(n + 1) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        rg[v].push_back(u);
    }

    vector<vector<int>> run() {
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
            int id = (int)comps.size() + 1;
            vector<int> comp;
            vector<int> st{s};
            cid[s] = id;
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();
                comp.push_back(u);
                for (int v : rg[u]) {
                    if (!cid[v]) {
                        cid[v] = id;
                        st.push_back(v);
                    }
                }
            }
            sort(comp.begin(), comp.end());
            comps.push_back(comp);
        }
        sort(comps.begin(), comps.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });
        return comps;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    Kosaraju solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    auto comps = solver.run();
    cout << comps.size() << '\n';
    for (auto& c : comps) {
        for (size_t i = 0; i < c.size(); i++) cout << (i ? " " : "") << c[i];
        cout << '\n';
    }
    return 0;
}
