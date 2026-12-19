

#pragma once

#include <numeric>
#include <vector>

namespace gta {

class DisjointSet {
public:
    explicit DisjointSet(int n = 0) : parent_(n + 1), rank_(n + 1, 0), size_(n + 1, 1) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int x) {
        while (parent_[x] != x) {
            parent_[x] = parent_[parent_[x]];
            x = parent_[x];
        }
        return x;
    }

    bool same(int a, int b) { return find(a) == find(b); }


    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (rank_[a] < rank_[b]) std::swap(a, b);
        parent_[b] = a;
        size_[a] += size_[b];
        if (rank_[a] == rank_[b]) ++rank_[a];
        return true;
    }

    int componentSize(int x) { return size_[find(x)]; }


    int componentCount() {
        int cnt = 0;
        for (int i = 1; i < static_cast<int>(parent_.size()); ++i) {
            if (find(i) == i) ++cnt;
        }
        return cnt;
    }

private:
    std::vector<int> parent_;
    std::vector<int> rank_;
    std::vector<int> size_;
};

}
