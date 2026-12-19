#include <bits/stdc++.h>
using namespace std;

class EulerTrail {
public:
    int n, m, dir;
    vector<pair<int, int>> edges;
    vector<vector<pair<int, int>>> adj;
    vector<int> indeg, outdeg;

    EulerTrail(int n, int dir) : n(n), m(0), dir(dir), adj(n + 1), indeg(n + 1, 0), outdeg(n + 1, 0) {}

    void addEdge(int u, int v) {
        int id = m++;
        edges.push_back({u, v});
        adj[u].push_back({v, id});
        outdeg[u]++;
        if (dir == 0) {
            adj[v].push_back({u, id});
            outdeg[v]++;
        } else {
            indeg[v]++;
        }
    }

    bool run(vector<int>& trail) {
        int start = -1;
        if (dir == 0) {
            int odd = 0, firstOdd = -1;
            for (int v = 1; v <= n; v++) {
                if ((int)adj[v].size() % 2) {
                    odd++;
                    if (firstOdd == -1) firstOdd = v;
                }
            }
            if (odd != 0 && odd != 2) return false;
            if (odd == 2) {
                start = firstOdd;
            } else {
                for (int v = 1; v <= n; v++) {
                    if (!adj[v].empty()) {
                        start = v;
                        break;
                    }
                }
            }
        } else {
            int p = 0, q = 0, ip = -1, iq = -1;
            for (int v = 1; v <= n; v++) {
                if (outdeg[v] - indeg[v] == 1) {
                    p++;
                    ip = v;
                } else if (indeg[v] - outdeg[v] == 1) {
                    q++;
                    iq = v;
                } else if (outdeg[v] != indeg[v]) {
                    return false;
                }
            }
            if (p == 0 && q == 0) {
                for (int v = 1; v <= n; v++) {
                    if (outdeg[v] > 0) {
                        start = v;
                        break;
                    }
                }
            } else if (p == 1 && q == 1) {
                start = ip;
            } else {
                return false;
            }
        }
        if (m == 0) {
            trail = {1};
            return true;
        }
        if (start == -1) return false;
        for (int v = 1; v <= n; v++) sort(adj[v].begin(), adj[v].end());
        vector<int> it(n + 1, 0), used(m, 0), st, res;
        st.push_back(start);
        while (!st.empty()) {
            int u = st.back();
            while (it[u] < (int)adj[u].size() && used[adj[u][it[u]].second]) it[u]++;
            if (it[u] < (int)adj[u].size()) {
                auto [v, id] = adj[u][it[u]++];
                used[id] = 1;
                st.push_back(v);
            } else {
                res.push_back(u);
                st.pop_back();
            }
        }
        if ((int)res.size() != m + 1) return false;
        reverse(res.begin(), res.end());
        trail = res;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int dir, n, m;
    if (!(cin >> dir >> n >> m)) return 0;
    EulerTrail solver(n, dir);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    vector<int> trail;
    if (!solver.run(trail)) {
        cout << "NONE\n";
        return 0;
    }
    cout << trail.size() << '\n';
    for (size_t i = 0; i < trail.size(); i++) cout << (i ? " " : "") << trail[i];
    cout << '\n';
    return 0;
}
