#include <bits/stdc++.h>
using namespace std;

class TreeDiameter {
public:
    int n;
    vector<vector<int>> g;

    explicit TreeDiameter(int n) : n(n), g(n + 1) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    pair<int, int> farthest(int s, vector<int>& dist, vector<int>& par) {
        dist.assign(n + 1, -1);
        par.assign(n + 1, 0);
        queue<int> q;
        q.push(s);
        dist[s] = 0;
        int far = s;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (dist[u] > dist[far] || (dist[u] == dist[far] && u < far)) far = u;
            for (int v : g[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    par[v] = u;
                    q.push(v);
                }
            }
        }
        return {far, dist[far]};
    }

    void run(vector<int>& path) {
        vector<int> dist, par;
        int a = farthest(1, dist, par).first;
        int b = farthest(a, dist, par).first;
        path.clear();
        for (int cur = b; cur != 0; cur = par[cur]) {
            path.push_back(cur);
            if (cur == a) break;
        }
        reverse(path.begin(), path.end());
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    TreeDiameter solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    vector<int> path;
    solver.run(path);
    cout << path.size() - 1 << '\n';
    for (size_t i = 0; i < path.size(); i++) cout << (i ? " " : "") << path[i];
    cout << '\n';
    return 0;
}
