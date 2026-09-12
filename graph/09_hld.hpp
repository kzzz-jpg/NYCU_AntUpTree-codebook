#pragma once
#include "common.hpp"

struct HLD {
    int n,tim=0;
    vector<vector<int>> g;
    vector<int> p,dep,sz,son,top,in,out,rev;
    HLD(int n): n(n),g(n+1),p(n+1),dep(n+1),
        sz(n+1),son(n+1),top(n+1),in(n+1),
        out(n+1),rev(n+1) {}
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
        top[u]=t; in[u]=++tim; rev[tim]=u;
        if (son[u]) dfs2(son[u],t);
        for (int v:g[u])
            if (v!=p[u] && v!=son[u]) dfs2(v,v);
        out[u]=tim;
    }
    void build(int r=1) { tim=0; dfs(r,0); dfs2(r,r); }
    int lca(int u,int v) {
        while (top[u]!=top[v]) {
            if (dep[top[u]]<dep[top[v]]) swap(u,v);
            u=p[top[u]];
        }
        return dep[u]<dep[v]?u:v;
    }
    template<class F>
    void path(int u,int v,F f,bool edge=false) {
        while (top[u]!=top[v]) {
            if (dep[top[u]]<dep[top[v]]) swap(u,v);
            f(in[top[u]],in[u]); u=p[top[u]];
        }
        if (dep[u]>dep[v]) swap(u,v);
        if (in[u]+edge<=in[v]) f(in[u]+edge,in[v]);
    }
    int jump(int u,int k) {
        if (k<0 || k>=dep[u]) return 0;
        while (k>dep[u]-dep[top[u]]) {
            k-=dep[u]-dep[top[u]]+1; u=p[top[u]];
        }
        return rev[in[u]-k];
    }
};
