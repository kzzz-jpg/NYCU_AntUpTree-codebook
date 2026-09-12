#pragma once
#include <bits/stdc++.h>
using namespace std;

struct KTT {
    using ll=long long;
    using i128=__int128_t;
    static constexpr i128 inf=i128(1)<<120;
    struct Node { i128 k=0, v=0, die=inf, dx=0, dy=0;
        };
    int n;
    vector<Node> t;
    KTT(const vector<ll>& k, const vector<ll>& b) :
        n(int(k.size())-1), t(4*n) {
        assert(n  &&  k.size()==b.size()); build(1, 1,
            n, k, b);
    }
    void pull(int p) {
        Node a=t[p*2], b=t[p*2+1];
        if(a.v<b.v  ||  (a.v==b.v  &&  a.k<b.k))
            swap(a, b);
        t[p].v=a.v; t[p].k=a.k;
        t[p].die=min(a.die,b.die);
        if(a.k<b.k) t[p].die=min(t[p].die,
            (a.v-b.v)/(b.k-a.k)+1);
    }
    void build(int p, int l, int r, const vector<ll>&
        k, const vector<ll>& b) {
        if(l==r) { t[p].k=k[l]; t[p].v=b[l]; return; }
        int m=(l+r)/2;
        build(p*2, l, m, k, b); build(p*2+1, m+1, r,
            k, b); pull(p);
    }
    void apply(int p, i128 x, i128 y) {
        t[p].v+=t[p].k*x+y; t[p].dx+=x; t[p].dy+=y;
        if(t[p].die!=inf) t[p].die-=x;
    }
    void push(int p) {
        apply(p*2, t[p].dx, t[p].dy); apply(p*2+1,
            t[p].dx, t[p].dy);
        t[p].dx=t[p].dy=0;
    }
    void upd(int p, int l, int r, int ql, int qr, i128
        x, i128 y) {
        if(qr<l || r<ql) return;
        if(ql<=l  &&  r<=qr  &&  x<t[p].die) {
            apply(p, x, y); return; }
        push(p); int m=(l+r)/2;
        upd(p*2, l, m, ql, qr, x, y); upd(p*2+1, m+1,
            r, ql, qr, x, y); pull(p);
    }
    void upd(int l, int r, ll x, ll y=0) {
        assert(x>=0); upd(1,1,n,l,r,x,y);
    }
    i128 qry(int p, int l, int r, int ql, int qr) {
        if(qr<l || r<ql) return -inf;
        if(ql<=l && r<=qr) return t[p].v;
        push(p); int m=(l+r)/2;
        return max(qry(p*2, l, m, ql, qr), qry(p*2+1,
            m+1, r, ql, qr));
    }
    i128 qry(int l, int r) { return qry(1,1,n,l,r); }
};
