#pragma once
#include <bits/stdc++.h>
using namespace std;

namespace gta {

class Planarity {
public:
    int n;
    vector<pair<int, int>> edges;

    explicit Planarity(int n) : n(n) {}

    void addEdge(int u, int v) {
        edges.push_back({u, v});
    }

    bool isPlanar() {
        map<long long, int> eid;
        vector<pair<int, int>> es;
        for (auto [u, v] : edges) {
            if (u == v) continue;
            if (u > v) swap(u, v);
            long long key = 1LL * u * (n + 1) + v;
            if (eid.count(key)) continue;
            eid[key] = 1;
            es.push_back({u, v});
        }
        if (es.empty()) return true;
        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < (int)es.size(); i++) {
            adj[es[i].first].push_back(i);
            adj[es[i].second].push_back(i);
        }
        vector<int> dfn(n + 1, 0), low(n + 1, 0), stk;
        int timer = 0;
        vector<vector<int>> blocks;
        function<void(int, int)> dfs = [&](int u, int peid) {
            dfn[u] = low[u] = ++timer;
            for (int eid2 : adj[u]) {
                if (eid2 == peid) continue;
                int v = es[eid2].first ^ es[eid2].second ^ u;
                if (!dfn[v]) {
                    stk.push_back(eid2);
                    dfs(v, eid2);
                    low[u] = min(low[u], low[v]);
                    if (low[v] >= dfn[u]) {
                        vector<int> block;
                        while (true) {
                            int e = stk.back();
                            stk.pop_back();
                            block.push_back(e);
                            if (e == eid2) break;
                        }
                        blocks.push_back(block);
                    }
                } else if (dfn[v] < dfn[u]) {
                    stk.push_back(eid2);
                    low[u] = min(low[u], dfn[v]);
                }
            }
        };
        for (int s = 1; s <= n; s++) {
            if (!dfn[s]) dfs(s, -1);
        }
        for (auto& block : blocks) {
            if (block.size() <= 1) continue;
            vector<pair<int, int>> sub;
            for (int id : block) sub.push_back(es[id]);
            vector<vector<int>> faces;
            if (!dmpGraph(n, sub, faces)) return false;
        }
        return true;
    }

    vector<vector<int>> faces(int tn) {
        map<long long, int> eid;
        vector<pair<int, int>> es;
        for (auto [u, v] : edges) {
            if (u == v) continue;
            if (u > v) swap(u, v);
            long long key = 1LL * u * (tn + 1) + v;
            if (eid.count(key)) continue;
            eid[key] = 1;
            es.push_back({u, v});
        }
        vector<vector<int>> f;
        if (es.empty()) return f;
        if (!dmpGraph(tn, es, f)) return {};
        return f;
    }

private:
    struct Segment {
        vector<int> eids;
        vector<int> attach;
    };

    vector<int> findPath(int tn, const vector<pair<int, int>>& es, const Segment& seg, const vector<char>& inHv) {
        int s = seg.attach[0], t = seg.attach[1];
        vector<vector<int>> adj(tn + 1);
        for (int id : seg.eids) {
            int u = es[id].first, v = es[id].second;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<int> par(tn + 1, -1);
        par[s] = 0;
        vector<int> st{s};
        bool found = false;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            if (u == t) {
                found = true;
                break;
            }
            for (int v : adj[u]) {
                if (par[v] != -1) continue;
                if (inHv[v] && v != t) continue;
                par[v] = u;
                st.push_back(v);
            }
        }
        if (!found) return {};
        vector<int> p;
        for (int cur = t; cur != 0; cur = par[cur]) {
            p.push_back(cur);
            if (cur == s) break;
        }
        reverse(p.begin(), p.end());
        if (p.empty() || p.front() != s) return {};
        return p;
    }

    void splitFace(vector<vector<int>>& faces, int f, const vector<int>& p) {
        vector<int> face = faces[f];
        int s = p.front(), t = p.back();
        int k = face.size();
        int a = find(face.begin(), face.end(), s) - face.begin();
        int b = find(face.begin(), face.end(), t) - face.begin();
        vector<int> f1, f2;
        int pos = a;
        while (true) {
            f1.push_back(face[pos]);
            if (pos == b) break;
            pos = (pos + 1) % k;
        }
        while (true) {
            f2.push_back(face[pos]);
            if (pos == a) break;
            pos = (pos + 1) % k;
        }
        for (int i = 1; i <= (int)p.size() - 2; i++) f2.push_back(p[i]);
        for (int i = (int)p.size() - 2; i >= 1; i--) f1.push_back(p[i]);
        faces[f] = f1;
        faces.push_back(f2);
    }

    bool dmpGraph(int tn, const vector<pair<int, int>>& es, vector<vector<int>>& faces) {
        vector<vector<int>> adj(tn + 1);
        map<long long, int> eid;
        auto key = [&](int u, int v) -> long long {
            if (u > v) swap(u, v);
            return 1LL * u * (tn + 1) + v;
        };
        for (int i = 0; i < (int)es.size(); i++) {
            int u = es[i].first, v = es[i].second;
            adj[u].push_back(v);
            adj[v].push_back(u);
            eid[key(u, v)] = i;
        }
        for (int u = 1; u <= tn; u++) {
            sort(adj[u].begin(), adj[u].end());
            adj[u].erase(unique(adj[u].begin(), adj[u].end()), adj[u].end());
        }
        vector<char> hasV(tn + 1, 0);
        int vcount = 0;
        for (auto [u, v] : es) {
            if (!hasV[u]) {
                hasV[u] = 1;
                vcount++;
            }
            if (!hasV[v]) {
                hasV[v] = 1;
                vcount++;
            }
        }
        vector<int> par(tn + 1, -1), idx(tn + 1, 0), st;
        vector<char> vis(tn + 1, 0), onPath(tn + 1, 0);
        int t = -1;
        for (int s = 1; s <= tn && t == -1; s++) {
            if (vis[s] || adj[s].empty()) continue;
            vis[s] = onPath[s] = 1;
            par[s] = 0;
            st.push_back(s);
            while (!st.empty() && t == -1) {
                int u = st.back();
                if (idx[u] == (int)adj[u].size()) {
                    onPath[u] = 0;
                    st.pop_back();
                    continue;
                }
                int v = adj[u][idx[u]++];
                if (par[u] == v) continue;
                if (onPath[v]) {
                    t = v;
                    break;
                }
                if (vis[v]) continue;
                par[v] = u;
                vis[v] = onPath[v] = 1;
                st.push_back(v);
            }
            if (t != -1) break;
        }
        vector<int> c;
        if (t != -1) {
            for (int cur = st.back(); cur != t; cur = par[cur]) c.push_back(cur);
            c.push_back(t);
        }
        vector<char> inHv(tn + 1, 0), inHe(es.size(), 0);
        vector<int> hv;
        vector<pair<int, int>> he;
        faces.clear();
        if (!c.empty()) {
            int k = c.size();
            for (int i = 0; i < k; i++) {
                hv.push_back(c[i]);
                inHv[c[i]] = 1;
                int u = c[i], v = c[(i + 1) % k];
                int id = eid[key(u, v)];
                he.push_back({u, v});
                inHe[id] = 1;
            }
            faces.push_back(c);
            vector<int> other = c;
            reverse(other.begin(), other.end());
            faces.push_back(other);
        }
        while ((int)hv.size() != vcount || he.size() != es.size()) {
            vector<int> comp(tn + 1, -1);
            int cc = 0;
            for (int i = 1; i <= tn; i++) {
                if (inHv[i] || comp[i] != -1) continue;
                vector<int> stk2{i};
                comp[i] = cc;
                while (!stk2.empty()) {
                    int u = stk2.back();
                    stk2.pop_back();
                    for (int v : adj[u]) {
                        if (!inHv[v] && comp[v] == -1) {
                            comp[v] = cc;
                            stk2.push_back(v);
                        }
                    }
                }
                cc++;
            }
            vector<Segment> segs(cc);
            for (int id = 0; id < (int)es.size(); id++) {
                if (inHe[id]) continue;
                int u = es[id].first, v = es[id].second;
                if (!inHv[u] && !inHv[v]) {
                    segs[comp[u]].eids.push_back(id);
                } else if (!inHv[u] && inHv[v]) {
                    segs[comp[u]].eids.push_back(id);
                    segs[comp[u]].attach.push_back(v);
                } else if (inHv[u] && !inHv[v]) {
                    segs[comp[v]].eids.push_back(id);
                    segs[comp[v]].attach.push_back(u);
                } else {
                    Segment s;
                    s.eids.push_back(id);
                    s.attach = {u, v};
                    segs.push_back(s);
                }
            }
            for (auto& s : segs) {
                sort(s.attach.begin(), s.attach.end());
                s.attach.erase(unique(s.attach.begin(), s.attach.end()), s.attach.end());
            }
            vector<vector<int>> F(segs.size());
            for (int i = 0; i < (int)segs.size(); i++) {
                for (int j = 0; j < (int)faces.size(); j++) {
                    bool on = true;
                    for (int v : segs[i].attach) {
                        if (find(faces[j].begin(), faces[j].end(), v) == faces[j].end()) {
                            on = false;
                            break;
                        }
                    }
                    if (on) F[i].push_back(j);
                }
            }
            int b = -1;
            for (int i = 0; i < (int)F.size(); i++) {
                if (F[i].empty()) return false;
                if (F[i].size() == 1 && b == -1) b = i;
            }
            if (b == -1) b = 0;
            int f = F[b][0];
            vector<int> p = findPath(tn, es, segs[b], inHv);
            if (p.size() < 2) return false;
            splitFace(faces, f, p);
            for (int v : p) {
                if (!inHv[v]) {
                    inHv[v] = 1;
                    hv.push_back(v);
                }
            }
            for (int i = 0; i + 1 < (int)p.size(); i++) {
                int a = p[i], b2 = p[i + 1];
                int id = eid[key(a, b2)];
                he.push_back({a, b2});
                inHe[id] = 1;
            }
        }
        return true;
    }
};

}
