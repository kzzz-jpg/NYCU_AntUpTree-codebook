#pragma once
#include "common.hpp"

struct HLDLCA {
    vector<vector<int>> g;
    vector<int> p,dep,sz,son,top;
    HLDLCA(int n): g(n+1),p(n+1),dep(n+1),
        sz(n+1),son(n+1),top(n+1) {}
    void add(int u,int v) {
        g[u].push_back(v); g[v].push_back(u);
    }
    void dfs(int u,int f) {
        p[u]=f; dep[u]=dep[f]+1; sz[u]=1; son[u]=0;
        for (int v:g[u]) if (v!=f) {
            dfs(v,u); sz[u]+=sz[v];
            if (sz[v]>sz[son[u]]) son[u]=v;
        }
    }
    void dfs2(int u,int t) {
        top[u]=t;
        for (int v:g[u]) if (v!=p[u])
            dfs2(v,v==son[u]?t:v);
    }
    void build(int r=1) { dfs(r,0); dfs2(r,r); }
    int lca(int u,int v) {
        while (top[u]!=top[v]) {
            if (dep[top[u]]<dep[top[v]]) swap(u,v);
            u=p[top[u]];
        }
        return dep[u]<dep[v]?u:v;
    }
};
