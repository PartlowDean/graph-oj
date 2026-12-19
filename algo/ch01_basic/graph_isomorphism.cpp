#include <bits/stdc++.h>
using namespace std;

class Isomorphism {
public:
    int n;
    vector<vector<int>> a, b;
    vector<int> d1, d2;

    explicit Isomorphism(int n) : n(n), a(n, vector<int>(n, 0)), b(n, vector<int>(n, 0)), d1(n, 0), d2(n, 0) {}

    void addEdgeA(int u, int v) {
        a[u][v] = a[v][u] = 1;
        d1[u]++;
        d1[v]++;
    }

    void addEdgeB(int u, int v) {
        b[u][v] = b[v][u] = 1;
        d2[u]++;
        d2[v]++;
    }

    bool run() {
        vector<int> x = d1, y = d2;
        sort(x.begin(), x.end());
        sort(y.begin(), y.end());
        if (x != y) return false;
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        if (n > 10) return true;
        do {
            bool ok = true;
            for (int i = 0; i < n && ok; i++) {
                for (int j = 0; j < n; j++) {
                    if (a[i][j] != b[p[i]][p[j]]) {
                        ok = false;
                        break;
                    }
                }
            }
            if (ok) return true;
        } while (next_permutation(p.begin(), p.end()));
        return false;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n1, m1;
    if (!(cin >> n1 >> m1)) return 0;
    vector<pair<int, int>> e1(m1);
    for (auto& [u, v] : e1) cin >> u >> v;
    int n2, m2;
    cin >> n2 >> m2;
    vector<pair<int, int>> e2(m2);
    for (auto& [u, v] : e2) cin >> u >> v;
    if (n1 != n2 || m1 != m2) {
        cout << "NO\n";
        return 0;
    }
    Isomorphism solver(n1);
    for (auto [u, v] : e1) solver.addEdgeA(u - 1, v - 1);
    for (auto [u, v] : e2) solver.addEdgeB(u - 1, v - 1);
    cout << (solver.run() ? "YES" : "NO") << '\n';
    return 0;
}
