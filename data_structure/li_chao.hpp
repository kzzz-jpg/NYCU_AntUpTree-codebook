#pragma once
#include <bits/stdc++.h>
using namespace std;

struct LiChao {
    using ll = long long;
    using i128 = __int128_t;
    static constexpr i128 inf = i128(1)<<126;
    struct Line {
        ll k=0, b=0;
        i128 at(ll x) const { return i128(k)*x+b; }
    };
    vector<ll> xs;
    vector<Line> t;
    vector<bool> has;
    LiChao(vector<ll> x): xs(move(x)) {
        assert(xs.size()>1);
        sort(xs.begin()+1, xs.end());
            xs.erase(unique(xs.begin()+1, xs.end()),
            xs.end());
        assert(!xs.empty()); t.resize(4*xs.size());
            has.resize(t.size());
    }
    void ins(int p, int l, int r, Line v) {
        if (!has[p]) { t[p]=v; has[p]=true; return; }
        int m=(l+r)/2;
        bool a=v.at(xs[l]) < t[p].at(xs[l]);
        bool b=v.at(xs[m]) < t[p].at(xs[m]);
        if (b) swap(t[p], v);
        if (l == r) return;
        if (a != b) ins(p*2, l, m, v);
        else ins(p*2+1, m+1, r, v);
    }
    void ins(int p, int l, int r, int ql, int qr, Line
        v) {
        if (qr < l || r < ql) return;
        if (ql <= l  &&  r <= qr) { ins(p, l, r, v);
            return; }
        int m=(l+r)/2;
        ins(p*2, l, m, ql, qr, v); ins(p*2+1, m+1, r,
            ql, qr, v);
    }
    void add(ll k, ll b) { ins(1, 1, int(xs.size())-1,
        {k, b}); }
    void segment(ll l, ll r, ll k, ll b) {
        if (l > r) return;
        int a=lower_bound(xs.begin()+1, xs.end(),
            l)-xs.begin();
        int c=upper_bound(xs.begin()+1, xs.end(),
            r)-xs.begin();
        ins(1, 1, int(xs.size())-1, a, c-1, {k,b});
    }
    i128 qry(ll x) const {
        int i=lower_bound(xs.begin()+1, xs.end(),
            x)-xs.begin();
        assert(i < (int)xs.size() && xs[i] == x);
        int p=1, l=1, r=int(xs.size())-1; i128
            ans=inf;
        while (true) {
            if (has[p]) ans=min(ans, t[p].at(x));
            if (l == r) return ans;
            int m=(l+r)/2;
            if (i <= m) { p*=2; r=m; } else { p=p*2+1;
                l=m+1; }
        }
    }
};
