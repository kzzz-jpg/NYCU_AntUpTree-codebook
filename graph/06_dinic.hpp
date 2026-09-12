#pragma once
#include "common.hpp"

struct Dinic {
    static constexpr ll INF = (1LL<<60);
    struct E { int v; ll c; };
    int n;
    vector<E> e{{0,0},{0,0}};
    vector<vector<int>> g;
    vector<int> d,cur;
    Dinic(int n): n(n),g(n+1),d(n+1),cur(n+1) {}
    int add(int u, int v, ll c) {
        int k=e.size();
        e.push_back({v,c}); e.push_back({u,0});
        g[u].push_back(k); g[v].push_back(k^1);
        return k;
    }
    bool bfs(int s, int t) {
        fill(d.begin(),d.end(),-1);
        queue<int> q; q.push(s); d[s]=0;
        while (!q.empty()) {
            int u=q.front(); q.pop();
            for (int k:g[u]) if (e[k].c && d[e[k].v]<0)
                d[e[k].v]=d[u]+1,q.push(e[k].v);
        }
        return d[t]>=0;
    }
    ll dfs(int u, int t, ll f) {
        if (u==t) return f;
        for (int &i=cur[u]; i<(int)g[u].size(); ++i) {
            int k=g[u][i],v=e[k].v;
            if (e[k].c && d[v]==d[u]+1) {
                ll z=dfs(v,t,min(f,e[k].c));
                if (z) {
                    e[k].c-=z; e[k^1].c+=z;
                    return z;
                }
            }
        }
        return 0;
    }
    ll flow(int s, int t, ll lim=INF) {
        assert(s!=t);
        ll ans=0;
        while (ans<lim && bfs(s,t)) {
            fill(cur.begin(),cur.end(),0);
            while (ans<lim) {
                ll z=dfs(s,t,lim-ans);
                if (!z) break;
                ans+=z;
            }
        }
        return ans;
    }
    vector<int> side(int s) {
        vector<int> vis(n+1);
        queue<int> q; q.push(s); vis[s]=1;
        while (!q.empty()) {
            int u=q.front(); q.pop();
            for (int k:g[u]) if (e[k].c && !vis[e[k].v])
                vis[e[k].v]=1,q.push(e[k].v);
        }
        return vis;
    }
};
