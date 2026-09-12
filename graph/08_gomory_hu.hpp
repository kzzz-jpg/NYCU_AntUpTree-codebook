#pragma once
#include "06_dinic.hpp"

struct GomoryHu {
    int n;
    vector<tuple<int,int,ll>> e;
    vector<int> p;
    vector<ll> val;
    vector<vector<pair<int,ll>>> tr;
    GomoryHu(int n): n(n),p(n+1,1),val(n+1),tr(n+1) {
        p[1]=0;
    }
    void add(int u, int v, ll c) { e.push_back({u,v,c}); }
    void build() {
        fill(p.begin(),p.end(),1); p[1]=0;
        fill(val.begin(),val.end(),0);
        tr.assign(n+1,{});
        for (int s=2; s<=n; ++s) {
            int t=p[s];
            Dinic d(n);
            for (auto [u,v,c]:e) {
                d.add(u,v,c); d.add(v,u,c);
            }
            ll f=d.flow(s,t);
            auto vis=d.side(s);
            for (int i=s+1; i<=n; ++i)
                if (p[i]==t && vis[i]) p[i]=s;
            if (p[t] && vis[p[t]]) {
                p[s]=p[t]; p[t]=s;
                val[s]=val[t]; val[t]=f;
            } else val[s]=f;
        }
        for (int u=2; u<=n; ++u) {
            tr[u].push_back({p[u],val[u]});
            tr[p[u]].push_back({u,val[u]});
        }
    }
};
