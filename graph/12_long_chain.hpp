#pragma once
#include "common.hpp"

struct LongChain {
    int n,tim=0;
    vector<vector<int>> g;
    vector<int> p,dep,len,son,in,rev,ans;
    vector<int> buf;
    LongChain(int n): n(n),g(n+1),p(n+1),dep(n+1),
        len(n+1),son(n+1),in(n+1),rev(n+1),
        ans(n+1),buf(n+2) {}
    void add(int u,int v) {
        g[u].push_back(v); g[v].push_back(u);
    }
    void dfs(int u,int f) {
        p[u]=f; dep[u]=dep[f]+1; len[u]=1; son[u]=0;
        for (int v:g[u]) if (v!=f) {
            dfs(v,u);
            if (len[v]+1>len[u]) len[u]=len[v]+1,son[u]=v;
        }
    }
    void order(int u) {
        in[u]=++tim; rev[tim]=u;
        if (son[u]) order(son[u]);
        for (int v:g[u])
            if (v!=p[u] && v!=son[u]) order(v);
    }
    int &at(int u,int d) { return buf[in[u]+d]; }
    void dp(int u) {
        at(u,0)=1; ans[u]=0;
        if (son[u]) {
            int v=son[u]; dp(v); ans[u]=ans[v]+1;
            if (at(u,ans[u])==1) ans[u]=0;
        }
        for (int v:g[u]) if (v!=p[u] && v!=son[u]) {
            dp(v);
            for (int d=0; d<len[v]; ++d) {
                int k=d+1; at(u,k)+=at(v,d);
                if (at(u,k)>at(u,ans[u]) ||
                    (at(u,k)==at(u,ans[u]) && k<ans[u]))
                    ans[u]=k;
            }
        }
    }
    void build(int r=1) {
        tim=0; fill(buf.begin(),buf.end(),0);
        dfs(r,0); order(r); dp(r);
    }
};
