#pragma once
#include <bits/stdc++.h>
using namespace std;

struct RangeKth {
    using ll = long long;
    struct Node { int l=0, r=0, s=0; };
    vector<Node> t = vector<Node>(1);
    vector<int> rt;
    vector<ll> xs;
    RangeKth(const vector<ll>& a) :  rt(a.size()),
        xs(a) {
        assert(a.size()>1);
        sort(xs.begin()+1, xs.end());
            xs.erase(unique(xs.begin()+1, xs.end()),
            xs.end());
        for (int i=1; i<(int)a.size(); ++i) {
            int x = lower_bound(xs.begin()+1,
                xs.end(), a[i])-xs.begin();
            rt[i] = upd(rt[i-1], 1, int(xs.size())-1,
                x);
        }
    }
    int upd(int p, int l, int r, int x) {
        int q = t.size(); t.push_back(t[p]); ++t[q].s;
        if (l == r) return q;
        int m = (l+r)/2;
        if (x <= m) { int a = upd(t[q].l, l, m, x);
            t[q].l = a; }
        else { int a = upd(t[q].r, m+1, r, x); t[q].r
            = a; }
        return q;
    }
    ll kth(int l, int r, int k) const {
        assert(1 <= l  &&  l <= r  &&  r <
            (int)rt.size()  &&  1 <= k  &&  k <=
            r-l+1);
        int a=rt[l-1], b=rt[r], x=1,
            y=int(xs.size())-1;
        while (x < y) {
            int m=(x+y)/2, c=t[t[b].l].s-t[t[a].l].s;
            if (k <= c) { a=t[a].l; b=t[b].l; y=m; }
            else { k-=c; a=t[a].r; b=t[b].r; x=m+1; }
        }
        return xs[x];
    }
};
