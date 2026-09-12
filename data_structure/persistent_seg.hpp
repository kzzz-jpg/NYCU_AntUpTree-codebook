#pragma once
#include <bits/stdc++.h>
using namespace std;

struct PersistentSeg {
    using ll = long long;
    struct Node { int l=0, r=0; ll s=0; };
    int n;
    vector<Node> t = vector<Node>(1);
    PersistentSeg(int n): n(n) { assert(n > 0); }
    int upd(int p, int l, int r, int x, ll v) {
        int q = t.size(); t.push_back(t[p]); t[q].s +=
            v;
        if (l == r) return q;
        int m = (l+r)/2;
        if (x <= m) { int a = upd(t[q].l, l, m, x, v);
            t[q].l = a; }
        else { int a = upd(t[q].r, m+1, r, x, v);
            t[q].r = a; }
        return q;
    }
    ll qry(int p, int l, int r, int ql, int qr) const
        {
        if (!p || qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return t[p].s;
        int m = (l+r)/2;
        return qry(t[p].l, l, m, ql, qr) + qry(t[p].r,
            m+1, r, ql, qr);
    }
    int upd(int rt, int x, ll v) { return upd(rt, 1,
        n, x, v); }
    ll qry(int rt, int l, int r) const { return
        qry(rt, 1, n, l, r); }
};
