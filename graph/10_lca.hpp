#pragma once
#include "common.hpp"

struct LCA {
    static constexpr ll INF=LLONG_MAX;
    struct A { ll mn=INF,mx=LLONG_MIN; };
    static A join(A a,A b) {
        return {min(a.mn,b.mn),max(a.mx,b.mx)};
    }
    int n,lg=1;
    vector<vector<pair<int,ll>>> g;
    vector<int> dep;
    vector<ll> w;
    vector<vector<int>> up;
    vector<vector<A>> pt,ed;
    LCA(int n): n(n),g(n+1),dep(n+1),w(n+1) {
        while ((1LL<<lg)<=n) ++lg;
        up.assign(lg,vector<int>(n+1));
        pt.assign(lg,vector<A>(n+1)); ed=pt;
    }
    void add(int u,int v,ll c=0) {
        g[u].push_back({v,c}); g[v].push_back({u,c});
    }
    void dfs(int u,int f) {
        up[0][u]=f; dep[u]=dep[f]+1;
        pt[0][u]={w[u],w[u]};
        for (int j=1; j<lg; ++j) {
            int a=up[j-1][u];
            up[j][u]=up[j-1][a];
            pt[j][u]=join(pt[j-1][u],pt[j-1][a]);
            ed[j][u]=join(ed[j-1][u],ed[j-1][a]);
        }
        for (auto [v,c]:g[u]) if (v!=f) {
            ed[0][v]={c,c}; dfs(v,u);
        }
    }
    void build(int r=1) { ed[0][r]=A{}; dfs(r,0); }
    int jump(int u,int k) {
        if (k<0 || k>=dep[u]) return 0;
        for (int j=0; j<lg; ++j)
            if (k>>j&1) u=up[j][u];
        return u;
    }
    int lca(int u,int v) {
        if (dep[u]<dep[v]) swap(u,v);
        u=jump(u,dep[u]-dep[v]);
        if (u==v) return u;
        for (int j=lg-1; j>=0; --j)
            if (up[j][u]!=up[j][v])
                u=up[j][u],v=up[j][v];
        return up[0][u];
    }
    A query(int u,int v,bool edge=false) {
        auto &a=edge?ed:pt;
        A res;
        if (dep[u]<dep[v]) swap(u,v);
        int k=dep[u]-dep[v];
        for (int j=0; j<lg; ++j) if (k>>j&1)
            res=join(res,a[j][u]),u=up[j][u];
        if (u!=v) {
            for (int j=lg-1; j>=0; --j)
                if (up[j][u]!=up[j][v]) {
                    res=join(res,join(a[j][u],a[j][v]));
                    u=up[j][u]; v=up[j][v];
                }
            res=join(res,join(a[0][u],a[0][v]));
            u=up[0][u];
        }
        if (!edge) res=join(res,{w[u],w[u]});
        return res;
    }
};
