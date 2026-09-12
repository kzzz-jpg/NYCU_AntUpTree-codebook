#pragma once
#include "common.hpp"

struct MCMF {
    static constexpr ll INF = (1LL<<60);
    struct E { int v; ll c,w; };
    int n;
    vector<E> e{{0,0,0},{0,0,0}};
    vector<vector<int>> g;
    MCMF(int n): n(n),g(n+1) {}
    int add(int u, int v, ll c, ll w) {
        int k=e.size();
        e.push_back({v,c,w}); e.push_back({u,0,-w});
        g[u].push_back(k); g[v].push_back(k^1);
        return k;
    }
    pair<ll,ll> flow(int s, int t, ll lim=INF) {
        assert(s!=t);
        vector<ll> h(n+1),d(n+1);
        vector<int> pre(n+1);
        for (int it=1; it<=n; ++it) {
            bool ok=true;
            for (int u=1; u<=n; ++u)
                for (int k:g[u]) {
                    auto [v,c,w]=e[k];
                    if (c && h[v]>h[u]+w)
                        h[v]=h[u]+w,ok=false;
                }
            if (ok) break;
            if (it==n) throw runtime_error("negative cycle");
        }
        ll f=0,cost=0;
        while (f<lim) {
            fill(d.begin(),d.end(),INF); d[s]=0;
            priority_queue<pair<ll,int>,
                vector<pair<ll,int>>,greater<pair<ll,int>>> q;
            q.push({0,s});
            while (!q.empty()) {
                auto [du,u]=q.top(); q.pop();
                if (du!=d[u]) continue;
                for (int k:g[u]) {
                    auto [v,c,w]=e[k];
                    ll z=du+w+h[u]-h[v];
                    if (c && z<d[v])
                        d[v]=z,pre[v]=k,q.push({z,v});
                }
            }
            if (d[t]==INF) break;
            for (int u=1; u<=n; ++u)
                if (d[u]!=INF) h[u]+=d[u];
            ll z=lim-f;
            for (int v=t; v!=s; v=e[pre[v]^1].v)
                z=min(z,e[pre[v]].c);
            for (int v=t; v!=s; v=e[pre[v]^1].v) {
                int k=pre[v];
                e[k].c-=z; e[k^1].c+=z;
                cost+=z*e[k].w;
            }
            f+=z;
        }
        return {f,cost};
    }
};
