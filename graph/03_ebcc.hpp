#pragma once
#include "common.hpp"

struct EBCC {
    int n, tim = 0, cnt = 0;
    vector<pair<int,int>> e{{0,0}};
    vector<vector<pair<int,int>>> g;
    vector<vector<int>> tr;
    vector<int> dfn, low, id, br;
    EBCC(int n): n(n), g(n+1), dfn(n+1),
        low(n+1), id(n+1) {}
    int add(int u, int v) {
        int k = e.size(); e.push_back({u,v});
        g[u].push_back({v,k});
        g[v].push_back({u,k});
        return k;
    }
    void dfs(int u, int pe) {
        dfn[u] = low[u] = ++tim;
        for (auto [v,k] : g[u]) {
            if (k == pe) continue;
            if (!dfn[v]) {
                dfs(v,k);
                low[u] = min(low[u],low[v]);
                br[k] = low[v] > dfn[u];
            } else low[u] = min(low[u],dfn[v]);
        }
    }
    void paint(int u) {
        id[u] = cnt;
        for (auto [v,k] : g[u])
            if (!br[k] && !id[v]) paint(v);
    }
    int build() {
        tim = cnt = 0;
        fill(dfn.begin(),dfn.end(),0);
        fill(id.begin(),id.end(),0);
        br.assign(e.size(),0);
        for (int u=1; u<=n; ++u)
            if (!dfn[u]) dfs(u,0);
        for (int u=1; u<=n; ++u)
            if (!id[u]) ++cnt, paint(u);
        tr.assign(cnt+1,{});
        for (int k=1; k<(int)e.size(); ++k)
            if (br[k]) {
                auto [u,v] = e[k];
                tr[id[u]].push_back(id[v]);
                tr[id[v]].push_back(id[u]);
            }
        return cnt;
    }
};
