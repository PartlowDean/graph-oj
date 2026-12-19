

#include <algorithm>
#include <iostream>
#include <vector>

namespace gta {

class Hungarian {
public:
    Hungarian(int nL, int nR) : nL_(nL), nR_(nR), adj_(nL + 1), matchL_(nL + 1, 0), matchR_(nR + 1, 0) {}

    void addEdge(int u, int v) { adj_[u].push_back(v); }


    int run() {
        int cnt = 0;
        for (int u = 1; u <= nL_; ++u) {
            seenR_.assign(nR_ + 1, 0);
            if (tryAugment(u)) ++cnt;
        }
        return cnt;
    }

    const std::vector<int>& matchL() const { return matchL_; }
    const std::vector<int>& matchR() const { return matchR_; }

private:

    bool tryAugment(int u) {
        for (int v : adj_[u]) {
            if (seenR_[v]) continue;
            seenR_[v] = 1;
            if (matchR_[v] == 0 || tryAugment(matchR_[v])) {
                matchL_[u] = v;
                matchR_[v] = u;
                return true;
            }
        }
        return false;
    }

    int nL_, nR_;
    std::vector<std::vector<int>> adj_;
    std::vector<int> matchL_, matchR_;
    std::vector<char> seenR_;
};

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int nL, nR, m;
    if (!(std::cin >> nL >> nR >> m)) return 0;

    gta::Hungarian solver(nL, nR);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        solver.addEdge(u, v);
    }

    int k = solver.run();
    std::cout << k << '\n';
    const auto& matchL = solver.matchL();
    for (int u = 1; u <= nL; ++u) {
        if (matchL[u]) std::cout << u << ' ' << matchL[u] << '\n';
    }
    return 0;
}
