

#pragma once

#include <algorithm>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>

namespace gta {

class MaxFlow {
public:
    static constexpr long long kCapInf = std::numeric_limits<long long>::max() / 4;

    explicit MaxFlow(int n = 0) : n_(n), g_(static_cast<std::size_t>(n) + 1) {}

    int n() const { return n_; }


    void addEdge(int u, int v, long long c) {
        check(u);
        check(v);
        int iu = static_cast<int>(g_[u].size());
        int iv = static_cast<int>(g_[v].size());
        g_[u].push_back({v, c, iv});
        g_[v].push_back({u, 0, iu});
        orig_.push_back({u, v, c, iu});
    }


    void addUndirectedEdge(int u, int v, long long c) {
        addEdge(u, v, c);
        addEdge(v, u, c);
    }


    long long runDfs(int s, int t) {
        long long flow = 0;
        while (true) {
            visited_.assign(n_ + 1, 0);
            visited_[s] = 1;
            long long pushed = dfsAugment(s, t, kCapInf);
            if (pushed == 0) break;
            flow += pushed;
        }
        return flow;
    }


    long long runBfs(int s, int t) {
        long long flow = 0;
        while (true) {
            std::vector<int> prevV(n_ + 1, -1), prevE(n_ + 1, -1);
            std::queue<int> q;
            q.push(s);
            prevV[s] = s;
            while (!q.empty() && prevV[t] == -1) {
                int u = q.front();
                q.pop();
                for (int i = 0; i < static_cast<int>(g_[u].size()); ++i) {
                    const Edge& e = g_[u][i];
                    if (e.cap > 0 && prevV[e.to] == -1) {
                        prevV[e.to] = u;
                        prevE[e.to] = i;
                        q.push(e.to);
                    }
                }
            }
            if (prevV[t] == -1) break;

            long long bottleneck = kCapInf;
            for (int v = t; v != s; v = prevV[v]) {
                bottleneck = std::min(bottleneck, g_[prevV[v]][prevE[v]].cap);
            }
            for (int v = t; v != s; v = prevV[v]) {
                Edge& e = g_[prevV[v]][prevE[v]];
                e.cap -= bottleneck;
                g_[v][e.rev].cap += bottleneck;
            }
            flow += bottleneck;
        }
        return flow;
    }


    std::vector<char> sourceSide(int s) const {
        std::vector<char> inS(n_ + 1, 0);
        std::queue<int> q;
        q.push(s);
        inS[s] = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const Edge& e : g_[u]) {
                if (e.cap > 0 && !inS[e.to]) {
                    inS[e.to] = 1;
                    q.push(e.to);
                }
            }
        }
        return inS;
    }

    struct CutEdge {
        int u, v;
        long long cap;
    };


    std::vector<CutEdge> cutEdges(const std::vector<char>& inS) const {
        std::vector<CutEdge> res;
        for (const auto& o : orig_) {
            if (inS[o.u] && !inS[o.v]) res.push_back({o.u, o.v, o.cap});
        }
        return res;
    }

private:
    struct Edge {
        int to;
        long long cap;
        int rev;
    };

    struct Orig {
        int u, v;
        long long cap;
        int idx;
    };

    void check(int v) const {
        if (v < 1 || v > n_) throw std::out_of_range("gta::MaxFlow: vertex out of range");
    }

    long long dfsAugment(int u, int t, long long limit) {
        if (u == t) return limit;
        for (Edge& e : g_[u]) {
            if (e.cap <= 0 || visited_[e.to]) continue;
            visited_[e.to] = 1;
            long long pushed = dfsAugment(e.to, t, std::min(limit, e.cap));
            if (pushed > 0) {
                e.cap -= pushed;
                g_[e.to][e.rev].cap += pushed;
                return pushed;
            }
        }
        return 0;
    }

    int n_;
    std::vector<std::vector<Edge>> g_;
    std::vector<Orig> orig_;
    std::vector<char> visited_;
};

}
