#include <bits/stdc++.h>
using namespace std;

class FaceColoring {
public:
    int f;
    vector<vector<int>> faces;
    vector<vector<int>> dual;
    vector<int> col;
    long long nodes = 0;
    long long limit = 2000000;

    explicit FaceColoring(int f) : f(f), faces(f), dual(f), col(f, 0) {}

    void buildDual() {
        map<pair<int, int>, vector<int>> edgeFaces;
        for (int i = 0; i < f; i++) {
            int k = faces[i].size();
            for (int j = 0; j < k; j++) {
                int a = faces[i][j], b = faces[i][(j + 1) % k];
                if (a > b) swap(a, b);
                edgeFaces[{a, b}].push_back(i);
            }
        }
        set<pair<int, int>> seen;
        for (auto& [e, v] : edgeFaces) {
            if (v.size() < 2) continue;
            for (int i = 0; i < (int)v.size(); i++) {
                for (int j = i + 1; j < (int)v.size(); j++) {
                    int a = v[i], b = v[j];
                    if (a == b) continue;
                    if (a > b) swap(a, b);
                    if (!seen.count({a, b})) {
                        seen.insert({a, b});
                        dual[a].push_back(b);
                        dual[b].push_back(a);
                    }
                }
            }
        }
    }

    bool dfs(int idx, int used, const vector<int>& order, int k) {
        if (++nodes > limit) return false;
        if (idx == f) return true;
        int v = order[idx];
        int mx = min(k, used + 1);
        for (int c = 1; c <= mx; c++) {
            bool ok = true;
            for (int u : dual[v]) {
                if (col[u] == c) {
                    ok = false;
                    break;
                }
            }
            if (!ok) continue;
            col[v] = c;
            if (dfs(idx + 1, max(used, c), order, k)) return true;
            col[v] = 0;
            if (nodes > limit) return false;
        }
        return false;
    }

    vector<int> run() {
        buildDual();
        vector<int> order(f);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            if (dual[a].size() != dual[b].size()) return dual[a].size() > dual[b].size();
            return a < b;
        });
        for (int k = 4; k <= 5; k++) {
            fill(col.begin(), col.end(), 0);
            nodes = 0;
            if (k == 5) limit = (long long)4e18;
            if (dfs(0, 0, order, k)) return col;
        }
        return col;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int f;
    if (!(cin >> f)) return 0;
    FaceColoring solver(f);
    for (int i = 0; i < f; i++) {
        int k;
        cin >> k;
        solver.faces[i].resize(k);
        for (int j = 0; j < k; j++) cin >> solver.faces[i][j];
    }
    vector<int> res = solver.run();
    int used = 0;
    for (int c : res) used = max(used, c);
    cout << used << '\n';
    for (int i = 0; i < f; i++) cout << (i ? " " : "") << res[i];
    cout << '\n';
    return 0;
}
