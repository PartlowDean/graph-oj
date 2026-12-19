#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN = 5005;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<bitset<MAXN>> r(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        r[u].set(v);
    }
    for (int i = 1; i <= n; i++) r[i].set(i);
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            if (r[i].test(k)) r[i] |= r[k];
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cout << (j > 1 ? " " : "") << (r[i].test(j) ? 1 : 0);
        }
        cout << '\n';
    }
    return 0;
}
