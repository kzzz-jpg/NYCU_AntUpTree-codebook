#pragma once
#include "common.hpp"

struct Hungarian {
    static constexpr ll INF = (1LL<<60);
    int n, m;
    vector<vector<ll>> w;
    vector<int> mat;
    Hungarian(int n, int m): n(n), m(m),
        w(n+1,vector<ll>(m+1,-INF)), mat(n+1) {}
    void add(int x, int y, ll v) {
        w[x][y] = max(w[x][y],v);
    }
    ll any() {
        Hungarian h(n,m+n);
        for (int u=1; u<=n; ++u) {
            for (int v=1; v<=m; ++v)
                if (w[u][v]!=-INF) h.add(u,v,w[u][v]);
            h.add(u,m+u,0);
        }
        ll ans=*h.solve();
        for (int u=1; u<=n; ++u)
            mat[u]=h.mat[u]<=m?h.mat[u]:0;
        return ans;
    }
    optional<ll> solve() {
        fill(mat.begin(),mat.end(),0);
        if (n > m) return nullopt;
        vector<ll> u(n+1),v(m+1);
        vector<int> p(m+1),pre(m+1);
        for (int i=1; i<=n; ++i) {
            p[0]=i;
            int j=0;
            vector<ll> d(m+1,INF);
            vector<int> vis(m+1);
            do {
                vis[j]=1;
                int x=p[j], y=0;
                ll dt=INF;
                for (int k=1; k<=m; ++k)
                    if (!vis[k]) {
                        if (w[x][k] != -INF) {
                            ll z=-w[x][k]-u[x]-v[k];
                            if (z<d[k]) d[k]=z,pre[k]=j;
                        }
                        if (d[k]<dt) dt=d[k],y=k;
                    }
                if (dt==INF) return nullopt;
                for (int k=0; k<=m; ++k)
                    if (vis[k]) u[p[k]]+=dt,v[k]-=dt;
                    else if (d[k]!=INF) d[k]-=dt;
                j=y;
            } while (p[j]);
            do {
                int k=pre[j]; p[j]=p[k]; j=k;
            } while (j);
        }
        ll ans=0;
        for (int j=1; j<=m; ++j)
            if (p[j]) mat[p[j]]=j,ans+=w[p[j]][j];
        return ans;
    }
};
