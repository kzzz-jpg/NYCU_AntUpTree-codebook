#pragma once
#include "common.hpp"

struct BlockCutTree {
    int n, b;
    vector<vector<int>> tr;
    BlockCutTree(int n, const vector<vector<int>>& blk):
        n(n), b((int)blk.size()-1), tr(n+b+1) {
        for (int i=1; i<=b; ++i)
            for (int u : blk[i]) {
                tr[u].push_back(n+i);
                tr[n+i].push_back(u);
            }
    }
};
