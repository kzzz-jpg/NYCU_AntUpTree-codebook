#pragma once
#include "common.hpp"

struct Centroid {
    static constexpr int INF=1000000000;
    int n;
    vector<vector<int>> g;
    vector<vector<pair<int,int>>> anc;
    vector<int> sz,dead,p,best;
    Centroid(int n): n(n),g(n+1),anc(n+1),sz(n+1),
        dead(n+1),p(n+1),best(n+1,INF) {}
    void add(int u,int v) {
        g[u].push_back(v); g[v].push_back(u);
    }
    int size(int u,int f) {
        sz[u]=1;
        for (int v:g[u]) if (v!=f && !dead[v])
            sz[u]+=size(v,u);
        return sz[u];
    }
    int center(int u,int f,int tot) {
        for (int v:g[u]) if (v!=f && !dead[v])
            if (sz[v]>tot/2) return center(v,u,tot);
        return u;
    }
    void collect(int u,int f,int c,int d) {
        anc[u].push_back({c,d});
        for (int v:g[u]) if (v!=f && !dead[v])
            collect(v,u,c,d+1);
    }
    void solve(int u,int f) {
        int c=center(u,0,size(u,0));
        p[c]=f; collect(c,0,c,0); dead[c]=1;
        for (int v:g[c]) if (!dead[v]) solve(v,c);
    }
    void build(int r=1) {
        fill(dead.begin(),dead.end(),0);
        fill(best.begin(),best.end(),INF);
        for (auto &a:anc) a.clear();
        solve(r,0);
    }
    void mark(int u) {
        for (auto [c,d]:anc[u]) best[c]=min(best[c],d);
    }
    int query(int u) {
        int ans=INF;
        for (auto [c,d]:anc[u]) ans=min(ans,best[c]+d);
        return ans==INF?-1:ans;
    }
};
