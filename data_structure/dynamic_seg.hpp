#pragma once
#include <bits/stdc++.h>
using namespace std;

struct DynamicSeg {
    using ll = long long;
    struct Node { int l=0, r=0; ll s=0, tag=0; };
    vector<Node> t = vector<Node>(1);
    ll lo, hi;
    int rt=0;
    DynamicSeg(ll lo, ll hi) :  lo(lo), hi(hi) {
        assert(lo <= hi); }
    int node() { t.push_back({}); return
        int(t.size())-1; }
    int upd(int p, ll l, ll r, ll ql, ll qr, ll v) {
        if (qr < l || r < ql) return p;
        if (!p) p = node();
        if (ql <= l && r <= qr) {
            t[p].s += (r-l+1)*v; t[p].tag += v; return
                p;
        }
        ll m = l+(r-l)/2;
        int a = upd(t[p].l, l, m, ql, qr, v);
        int b = upd(t[p].r, m+1, r, ql, qr, v);
        t[p].l = a; t[p].r = b;
        t[p].s = t[a].s + t[b].s + (r-l+1)*t[p].tag;
        return p;
    }
    ll qry(int p, ll l, ll r, ll ql, ll qr) const {
        if (!p || qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return t[p].s;
        ll m = l+(r-l)/2;
        return (min(r, qr)-max(l, ql)+1)*t[p].tag +
            qry(t[p].l, l, m, ql, qr) + qry(t[p].r,
                m+1, r, ql, qr);
    }
    void upd(ll l, ll r, ll v) { rt = upd(rt, lo, hi,
        l, r, v); }
    ll qry(ll l, ll r) const { return qry(rt, lo, hi,
        l, r); }
};
