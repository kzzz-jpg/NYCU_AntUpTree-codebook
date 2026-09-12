#pragma once
#include "01_scc.hpp"

struct SAT {
    int n;
    SCC s;
    vector<int> ans;
    SAT(int n): n(n), s(2*n), ans(n+1) {}
    int node(int x, bool v) { return x + v*n; }
    void either(int x, bool a, int y, bool b) {
        s.add(node(x, !a), node(y, b));
        s.add(node(y, !b), node(x, a));
    }
    void imply(int x, bool a, int y, bool b) {
        either(x, !a, y, b);
    }
    void force(int x, bool a) { either(x,a,x,a); }
    bool solve() {
        s.build();
        for (int i = 1; i <= n; ++i) {
            if (s.id[i] == s.id[i+n]) return false;
            ans[i] = s.id[i+n] < s.id[i];
        }
        return true;
    }
};
