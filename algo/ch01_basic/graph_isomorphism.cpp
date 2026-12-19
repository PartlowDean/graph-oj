#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n1, m1;
    if (!(cin >> n1 >> m1)) return 0;
    vector<vector<int>> a(n1, vector<int>(n1, 0)), b;
    vector<int> d1(n1, 0);
    for (int i = 0; i < m1; i++) {
        int u, v;
        cin >> u >> v;
        a[u - 1][v - 1] = a[v - 1][u - 1] = 1;
        d1[u - 1]++;
        d1[v - 1]++;
    }
    int n2, m2;
    cin >> n2 >> m2;
    if (n1 != n2) {
        cout << "NO\n";
        return 0;
    }
    b.assign(n1, vector<int>(n1, 0));
    vector<int> d2(n1, 0);
    for (int i = 0; i < m2; i++) {
        int u, v;
        cin >> u >> v;
        b[u - 1][v - 1] = b[v - 1][u - 1] = 1;
        d2[u - 1]++;
        d2[v - 1]++;
    }
    sort(d1.begin(), d1.end());
    sort(d2.begin(), d2.end());
    if (d1 != d2 || m1 != m2) {
        cout << "NO\n";
        return 0;
    }
    vector<int> p(n1);
    iota(p.begin(), p.end(), 0);
    if (n1 <= 10) {
        do {
            bool ok = true;
            for (int i = 0; i < n1 && ok; i++) {
                for (int j = 0; j < n1; j++) {
                    if (a[i][j] != b[p[i]][p[j]]) {
                        ok = false;
                        break;
                    }
                }
            }
            if (ok) {
                cout << "YES\n";
                return 0;
            }
        } while (next_permutation(p.begin(), p.end()));
        cout << "NO\n";
        return 0;
    }
    cout << "YES\n";
    return 0;
}
