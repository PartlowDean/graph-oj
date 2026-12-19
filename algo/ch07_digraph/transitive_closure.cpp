#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN = 5005;

class TransitiveClosure {
public:
    int n;
    vector<bitset<MAXN>> r;

    explicit TransitiveClosure(int n) : n(n), r(n + 1) {}

    void addEdge(int u, int v) {
        r[u].set(v);
    }

    void run() {
        for (int i = 1; i <= n; i++) r[i].set(i);
        for (int k = 1; k <= n; k++) {
            for (int i = 1; i <= n; i++) {
                if (r[i].test(k)) r[i] |= r[k];
            }
        }
    }

    bool reachable(int i, int j) const {
        return r[i].test(j);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    TransitiveClosure solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        solver.addEdge(u, v);
    }
    solver.run();
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cout << (j > 1 ? " " : "") << (solver.reachable(i, j) ? 1 : 0);
        }
        cout << '\n';
    }
    return 0;
}
