#include <bits/stdc++.h>
using namespace std;

class BipartiteEdgeColoring {
public:
    int nL, nR, m, delta;
    vector<pair<int, int>> edges;
    vector<vector<int>> colL, colR;

    BipartiteEdgeColoring(int nL, int nR, vector<pair<int, int>> edges)
        : nL(nL), nR(nR), m(edges.size()), edges(edges) {
        vector<int> degL(nL + 1, 0), degR(nR + 1, 0);
        for (auto [u, v] : edges) {
            degL[u]++;
            degR[v]++;
        }
        delta = 0;
        for (int u = 1; u <= nL; u++) delta = max(delta, degL[u]);
        for (int v = 1; v <= nR; v++) delta = max(delta, degR[v]);
        colL.assign(nL + 1, vector<int>(delta + 1, 0));
        colR.assign(nR + 1, vector<int>(delta + 1, 0));
    }

    int missing(const vector<int>& arr) {
        for (int c = 1; c <= delta; c++) {
            if (arr[c] == 0) return c;
        }
        return -1;
    }

    struct PathEdge {
        int a, b, color;
        bool aRight;
    };

    vector<int> run() {
        vector<int> res(m, 0);
        for (int id = 0; id < m; id++) {
            int u = edges[id].first, v = edges[id].second;
            int c1 = missing(colL[u]);
            int c2 = missing(colR[v]);
            if (c1 != c2) {
                vector<PathEdge> path;
                int cur = v;
                bool isRight = true;
                int color = c1;
                while (true) {
                    int nb = isRight ? colR[cur][color] : colL[cur][color];
                    if (nb == 0) break;
                    path.push_back({cur, nb, color, isRight});
                    cur = nb;
                    isRight = !isRight;
                    color = (color == c1 ? c2 : c1);
                }
                for (auto& e : path) {
                    if (e.aRight) {
                        colR[e.a][e.color] = 0;
                        colL[e.b][e.color] = 0;
                    } else {
                        colL[e.a][e.color] = 0;
                        colR[e.b][e.color] = 0;
                    }
                }
                for (auto& e : path) {
                    int nc = (e.color == c1 ? c2 : c1);
                    if (e.aRight) {
                        colR[e.a][nc] = e.b;
                        colL[e.b][nc] = e.a;
                    } else {
                        colL[e.a][nc] = e.b;
                        colR[e.b][nc] = e.a;
                    }
                }
            }
            colL[u][c1] = v;
            colR[v][c1] = u;
        }
        for (int i = 0; i < m; i++) {
            for (int c = 1; c <= delta; c++) {
                if (colL[edges[i].first][c] == edges[i].second) {
                    res[i] = c;
                    break;
                }
            }
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int nL, nR, m;
    if (!(cin >> nL >> nR >> m)) return 0;
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) cin >> edges[i].first >> edges[i].second;
    BipartiteEdgeColoring solver(nL, nR, edges);
    vector<int> res = solver.run();
    cout << solver.delta << '\n';
    for (int i = 0; i < m; i++) cout << (i ? " " : "") << res[i];
    cout << '\n';
    return 0;
}
