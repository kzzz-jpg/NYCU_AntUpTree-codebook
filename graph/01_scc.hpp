#pragma once
#include "common.hpp"

struct SCC {
    int n, tim = 0, cnt = 0;
    vector<vector<int>> g, dag, grp;
    vector<int> dfn, low, id, st;
    SCC(int n): n(n), g(n+1), dfn(n+1),
        low(n+1), id(n+1) {}
    void add(int u, int v) { g[u].push_back(v); }
    void dfs(int u) {
        dfn[u] = low[u] = ++tim;
        st.push_back(u);
        for (int v : g[u]) {
            if (!dfn[v]) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (!id[v])
                low[u] = min(low[u], dfn[v]);
        }
        if (low[u] != dfn[u]) return;
        ++cnt;
        while (true) {
            int v = st.back(); st.pop_back();
            id[v] = cnt;
            if (v == u) break;
        }
    }
    int build() {
        tim = cnt = 0; st.clear();
        fill(dfn.begin(), dfn.end(), 0);
        fill(id.begin(), id.end(), 0);
        for (int u = 1; u <= n; ++u)
            if (!dfn[u]) dfs(u);
        dag.assign(cnt+1, {});
        grp.assign(cnt+1, {});
        for (int u = 1; u <= n; ++u) {
            grp[id[u]].push_back(u);
            for (int v : g[u])
                if (id[u] != id[v])
                    dag[id[u]].push_back(id[v]);
        }
        for (auto &a : dag) {
            sort(a.begin(), a.end());
            a.erase(unique(a.begin(), a.end()), a.end());
        }
        return cnt;
    }
};
