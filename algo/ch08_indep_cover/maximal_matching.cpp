#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) cin >> edges[i].first >> edges[i].second;
    vector<char> used(n + 1, 0);
    vector<pair<int, int>> res;
    for (auto [u, v] : edges) {
        if (used[u] || used[v]) continue;
        used[u] = used[v] = 1;
        res.push_back({u, v});
    }
    cout << res.size() << '\n';
    for (auto [u, v] : res) cout << u << ' ' << v << '\n';
    return 0;
}
