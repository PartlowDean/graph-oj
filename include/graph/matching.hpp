#pragma once
#include <bits/stdc++.h>
using namespace std;

namespace gta {

class Blossom {
public:
    int n;
    vector<vector<int>> g;
    vector<int> match, p, base;
    vector<char> used, blossom;

    explicit Blossom(int n) : n(n), g(n), match(n, -1), p(n), base(n), used(n), blossom(n) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int lca(int a, int b) {
        vector<char> usedLca(n, 0);
        while (true) {
            a = base[a];
            usedLca[a] = 1;
            if (match[a] == -1) break;
            a = p[match[a]];
        }
        while (true) {
            b = base[b];
            if (usedLca[b]) return b;
            b = p[match[b]];
        }
    }

    void markPath(int v, int b, int children) {
        while (base[v] != b) {
            blossom[base[v]] = blossom[base[match[v]]] = 1;
            p[v] = children;
            children = match[v];
            v = p[match[v]];
        }
    }

    int findPath(int root) {
        fill(used.begin(), used.end(), 0);
        fill(p.begin(), p.end(), -1);
        iota(base.begin(), base.end(), 0);
        used[root] = 1;
        queue<int> q;
        q.push(root);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int u : g[v]) {
                if (base[v] == base[u] || match[v] == u) continue;
                if (u == root || (match[u] != -1 && p[match[u]] != -1)) {
                    int curbase = lca(v, u);
                    fill(blossom.begin(), blossom.end(), 0);
                    markPath(v, curbase, u);
                    markPath(u, curbase, v);
                    for (int i = 0; i < n; i++) {
                        if (blossom[base[i]]) {
                            base[i] = curbase;
                            if (!used[i]) {
                                used[i] = 1;
                                q.push(i);
                            }
                        }
                    }
                } else if (p[u] == -1) {
                    p[u] = v;
                    if (match[u] == -1) return u;
                    u = match[u];
                    used[u] = 1;
                    q.push(u);
                }
            }
        }
        return -1;
    }

    int maxMatching() {
        fill(match.begin(), match.end(), -1);
        int res = 0;
        for (int i = 0; i < n; i++) {
            if (match[i] != -1) continue;
            int v = findPath(i);
            if (v == -1) continue;
            res++;
            while (v != -1) {
                int pv = p[v], ppv = match[pv];
                match[v] = pv;
                match[pv] = v;
                v = ppv;
            }
        }
        return res;
    }
};

}
