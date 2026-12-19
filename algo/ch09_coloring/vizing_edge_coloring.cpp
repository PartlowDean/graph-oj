#include <bits/stdc++.h>
using namespace std;

class Vizing {
public:
    int n, m, delta, k;
    vector<pair<int, int>> edges;
    vector<vector<int>> nbrs, col, at;

    Vizing(int n, vector<pair<int, int>> edges) : n(n), m(edges.size()), edges(edges), nbrs(n) {
        vector<int> deg(n, 0);
        for (auto [u, v] : edges) {
            deg[u]++;
            deg[v]++;
        }
        delta = 0;
        for (int d : deg) delta = max(delta, d);
        k = delta + 1;
        col.assign(n, vector<int>(n, 0));
        at.assign(n, vector<int>(k + 1, -1));
    }

    int get(int x, int y) {
        return col[x][y];
    }

    void put(int x, int y, int c) {
        int old = col[x][y];
        if (old) {
            at[x][old] = -1;
            at[y][old] = -1;
            col[x][y] = col[y][x] = 0;
        }
        if (c) {
            col[x][y] = col[y][x] = c;
            at[x][c] = y;
            at[y][c] = x;
        }
    }

    int freeColor(int x) {
        for (int c = 1; c <= k; c++) {
            if (at[x][c] == -1) return c;
        }
        return -1;
    }

    vector<int> run() {
        vector<int> res(m, 0);
        for (int id = 0; id < m; id++) {
            int u = edges[id].first, v = edges[id].second;
            vector<int> fan{v};
            vector<char> inFan(n, 0);
            inFan[v] = 1;
            bool grown = true;
            while (grown) {
                grown = false;
                for (int x : nbrs[u]) {
                    int cx = col[u][x];
                    if (!inFan[x] && cx && at[fan.back()][cx] == -1) {
                        fan.push_back(x);
                        inFan[x] = 1;
                        grown = true;
                        break;
                    }
                }
            }
            int c = freeColor(u);
            int d = freeColor(fan.back());
            vector<pair<int, int>> path;
            int x = u, want = d;
            while (at[x][want] != -1) {
                int y = at[x][want];
                path.push_back({x, y});
                x = y;
                want = (want == d ? c : d);
            }
            vector<int> old;
            for (auto& e : path) old.push_back(col[e.first][e.second]);
            for (auto& e : path) put(e.first, e.second, 0);
            for (int i = 0; i < (int)path.size(); i++) {
                put(path[i].first, path[i].second, old[i] == d ? c : d);
            }
            int j = 0;
            while (at[fan[j]][d] != -1) j++;
            for (int i = 0; i < j; i++) {
                int nxt = col[u][fan[i + 1]];
                put(u, fan[i + 1], 0);
                put(u, fan[i], nxt);
            }
            put(u, fan[j], d);
        }
        for (int i = 0; i < m; i++) res[i] = col[edges[i].first][edges[i].second];
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        edges[i] = {u - 1, v - 1};
    }
    Vizing solver(n, edges);
    for (auto [u, v] : edges) {
        solver.nbrs[u].push_back(v);
        solver.nbrs[v].push_back(u);
    }
    vector<int> res = solver.run();
    cout << solver.k << '\n';
    for (int i = 0; i < m; i++) cout << (i ? " " : "") << res[i];
    cout << '\n';
    return 0;
}
