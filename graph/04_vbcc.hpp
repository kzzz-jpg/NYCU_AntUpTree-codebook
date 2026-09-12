#pragma once
#include "common.hpp"

struct VBCC {
    int n, tim = 0;
    vector<vector<pair<int,int>>> g;
    vector<vector<int>> blk{{}};
    vector<int> dfn, low, cut, st;
    int m = 0;
    VBCC(int n): n(n), g(n+1), dfn(n+1),
        low(n+1), cut(n+1) {}
    void add(int u, int v) {
        if (u == v) return;
        ++m;
        g[u].push_back({v,m});
        g[v].push_back({u,m});
    }
    void dfs(int u, int pe) {
        dfn[u] = low[u] = ++tim;
        st.push_back(u);
        int ch = 0;
        for (auto [v,k] : g[u]) {
            if (k == pe) continue;
            if (!dfn[v]) {
                ++ch; dfs(v,k);
                low[u] = min(low[u],low[v]);
                if (low[v] >= dfn[u]) {
                    if (pe || ch > 1) cut[u] = 1;
                    blk.push_back({u});
                    while (true) {
                        int x=st.back(); st.pop_back();
                        blk.back().push_back(x);
                        if (x == v) break;
                    }
                }
            } else low[u] = min(low[u],dfn[v]);
        }
        if (!pe && !ch) blk.push_back({u});
    }
    void build() {
        tim=0; blk.assign(1,{}); st.clear();
        fill(dfn.begin(),dfn.end(),0);
        fill(cut.begin(),cut.end(),0);
        for (int u=1; u<=n; ++u) if (!dfn[u]) {
            dfs(u,0); st.pop_back();
        }
    }
};
