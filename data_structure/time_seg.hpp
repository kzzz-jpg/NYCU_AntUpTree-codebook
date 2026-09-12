#pragma once
#include <bits/stdc++.h>
using namespace std;

struct RollbackDSU {
    struct Change { int a, b, sz; };
    vector<int> p, sz;
    vector<Change> st;
    int cc;
    RollbackDSU(int n) :  p(n+1), sz(n+1, 1), cc(n) {
        iota(p.begin(), p.end(), 0); }
    int find(int x) const { while (p[x] != x) x=p[x];
        return x; }
    bool join(int a, int b) {
        a=find(a); b=find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a,b);
        st.push_back({a, b, sz[a]}); p[b]=a;
            sz[a]+=sz[b]; --cc;
        return true;
    }
    int snap() const { return st.size(); }
    void rollback(int k) {
        while ((int)st.size() > k) {
            auto c=st.back(); st.pop_back();
            p[c.b]=c.b; sz[c.a]=c.sz; ++cc;
        }
    }
};
struct TimeSeg {
    int n;
    vector<vector<pair<int,int>>> t;
    TimeSeg(int n): n(n), t(4*max(1,n)) {}
    void add(int p, int l, int r, int ql, int qr,
        pair<int, int> e) {
        if (qr < l || r < ql) return;
        if (ql <= l  &&  r <= qr) { t[p].push_back(e);
            return; }
        int m=(l+r)/2;
        add(p*2, l, m, ql, qr, e); add(p*2+1, m+1, r,
            ql, qr, e);
    }
    void add(int l, int r, int u, int v) { if (l <= r)
        add(1, 1, n, l, r, {u, v}); }
    template<class F> void dfs(int p, int l, int r,
        RollbackDSU& d, F& f) const {
        int k=d.snap();
        for (auto [u,v]: t[p]) d.join(u,v);
        if (l == r) f(l, static_cast<const
            RollbackDSU&>(d));
        else {
            int m=(l+r)/2;
            dfs(p*2,l,m,d,f); dfs(p*2+1,m+1,r,d,f);
        }
        d.rollback(k);
    }
    template<class F> void run(RollbackDSU& d, F f)
        const { if(n) dfs(1, 1, n, d, f); }
};
