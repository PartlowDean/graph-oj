#include <bits/stdc++.h>
using namespace std;

class StoerWagner {
public:
    int n;
    vector<vector<long long>> w;

    explicit StoerWagner(int n) : n(n), w(n, vector<long long>(n, 0)) {}

    void addEdge(int u, int v, long long c) {
        w[u - 1][v - 1] += c;
        w[v - 1][u - 1] += c;
    }

    long long run() {
        if (n <= 1) return 0;
        vector<int> v(n);
        iota(v.begin(), v.end(), 0);
        long long ans = LLONG_MAX;
        while (v.size() > 1) {
            vector<long long> wt(n, 0);
            vector<char> used(n, 0);
            int prev = -1, sel = -1;
            for (int i = 0; i < (int)v.size(); i++) {
                sel = -1;
                for (int x : v) {
                    if (!used[x] && (sel == -1 || wt[x] > wt[sel])) sel = x;
                }
                if (i == (int)v.size() - 1) {
                    ans = min(ans, wt[sel]);
                    for (int x : v) {
                        if (x == sel) continue;
                        w[prev][x] += w[sel][x];
                        w[x][prev] += w[sel][x];
                    }
                    v.erase(find(v.begin(), v.end(), sel));
                    break;
                }
                used[sel] = 1;
                prev = sel;
                for (int x : v) {
                    if (!used[x]) wt[x] += w[sel][x];
                }
            }
        }
        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    StoerWagner solver(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        long long c;
        cin >> u >> v >> c;
        solver.addEdge(u, v, c);
    }
    cout << solver.run() << '\n';
    return 0;
}
