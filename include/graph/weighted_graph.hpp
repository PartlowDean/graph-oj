

#pragma once

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace gta {

constexpr long long kInf = std::numeric_limits<long long>::max() / 4;

class WeightedGraph {
public:
    struct Edge {
        int to;
        long long w;
    };

    explicit WeightedGraph(int n = 0) : n_(n), adj_(static_cast<std::size_t>(n) + 1) {}

    virtual ~WeightedGraph() = default;

    int n() const { return n_; }
    int m() const { return static_cast<int>(edges_.size()); }

    int addVertex() {
        adj_.emplace_back();
        return ++n_;
    }


    virtual void addEdge(int u, int v, long long w) {
        checkVertex(u);
        checkVertex(v);
        adj_[u].push_back({v, w});
        adj_[v].push_back({u, w});
        edges_.emplace_back(u, v, w);
    }

    const std::vector<Edge>& neighbors(int v) const {
        checkVertex(v);
        return adj_[v];
    }

    int degree(int v) const {
        checkVertex(v);
        return static_cast<int>(adj_[v].size());
    }


    const std::vector<std::tuple<int, int, long long>>& edges() const { return edges_; }

protected:
    void checkVertex(int v) const {
        if (v < 1 || v > n_) throw std::out_of_range("gta::WeightedGraph: vertex out of range");
    }

    int n_;
    std::vector<std::vector<Edge>> adj_;
    std::vector<std::tuple<int, int, long long>> edges_;
};


class WeightedDiGraph : public WeightedGraph {
public:
    using WeightedGraph::WeightedGraph;

    void addEdge(int u, int v, long long w) override {
        checkVertex(u);
        checkVertex(v);
        adj_[u].push_back({v, w});
        edges_.emplace_back(u, v, w);
    }
};

}
