

#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace gta {


class Graph {
public:
    explicit Graph(int n = 0) : n_(n), adj_(static_cast<std::size_t>(n) + 1) {}

    virtual ~Graph() = default;

    int n() const { return n_; }
    int m() const { return static_cast<int>(edges_.size()); }


    virtual int addVertex() {
        adj_.emplace_back();
        return ++n_;
    }


    virtual void addEdge(int u, int v) {
        checkVertex(u);
        checkVertex(v);
        adj_[u].push_back(v);
        adj_[v].push_back(u);
        edges_.emplace_back(u, v);
    }

    const std::vector<int>& neighbors(int v) const {
        checkVertex(v);
        return adj_[v];
    }

    int degree(int v) const {
        checkVertex(v);
        return static_cast<int>(adj_[v].size());
    }

    bool hasEdge(int u, int v) const {
        checkVertex(u);
        checkVertex(v);
        const auto& nb = adj_[u];
        return std::find(nb.begin(), nb.end(), v) != nb.end();
    }


    const std::vector<std::pair<int, int>>& edges() const { return edges_; }


    std::vector<int> incidentEdges(int v) const {
        checkVertex(v);
        std::vector<int> res;
        for (int i = 0; i < static_cast<int>(edges_.size()); ++i) {
            if (edges_[i].first == v || edges_[i].second == v) res.push_back(i);
        }
        return res;
    }

protected:
    void checkVertex(int v) const {
        if (v < 1 || v > n_) throw std::out_of_range("gta::Graph: vertex out of range");
    }

    int n_;
    std::vector<std::vector<int>> adj_;
    std::vector<std::pair<int, int>> edges_;
};


class DiGraph : public Graph {
public:
    explicit DiGraph(int n = 0) : Graph(n), inDeg_(static_cast<std::size_t>(n) + 1, 0) {}

    void addEdge(int u, int v) override {
        checkVertex(u);
        checkVertex(v);
        adj_[u].push_back(v);
        edges_.emplace_back(u, v);
        ++inDeg_[v];
    }

    int addVertex() override {
        inDeg_.push_back(0);
        return Graph::addVertex();
    }

    int outDegree(int v) const { return degree(v); }

    int inDegree(int v) const {
        checkVertex(v);
        if (inDeg_.size() != static_cast<std::size_t>(n_) + 1) rebuildInDegree();
        return inDeg_[v];
    }


    DiGraph reverse() const {
        DiGraph r(n_);
        for (const auto& e : edges_) r.addEdge(e.second, e.first);
        return r;
    }

private:
    void rebuildInDegree() const {
        inDeg_.assign(static_cast<std::size_t>(n_) + 1, 0);
        for (const auto& e : edges_) ++inDeg_[e.second];
    }

    mutable std::vector<int> inDeg_;
};

}
