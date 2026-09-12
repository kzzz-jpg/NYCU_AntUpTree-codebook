#pragma once
#include <bits/stdc++.h>
using namespace std;

struct RangeDistinct {
    struct Node { int l=0, r=0, s=0; };
    int n;
    vector<Node> t = vector<Node>(1);
    vector<int> rt;
    RangeDistinct(const vector<long long>& a) :
        n(int(a.size())-1), rt(n+1) {
        assert(n > 0);
        map<long long, int> last;
        for (int i=1; i<=n; ++i) {
            int p=rt[i-1];
            auto it=last.find(a[i]);
            if (it != last.end()) p=upd(p, 1, n,
                it->second, -1);
            rt[i]=upd(p, 1, n, i, 1); last[a[i]]=i;
        }
    }
    int upd(int p, int l, int r, int x, int v) {
        int q=t.size(); t.push_back(t[p]); t[q].s+=v;
        if (l == r) return q;
        int m=(l+r)/2;
        if (x <= m) { int a=upd(t[q].l, l, m, x, v);
            t[q].l=a; }
        else { int a=upd(t[q].r, m+1, r, x, v);
            t[q].r=a; }
        return q;
    }
    int qry(int p, int l, int r, int ql, int qr) const
        {
        if (!p || qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return t[p].s;
        int m=(l+r)/2;
        return qry(t[p].l, l, m, ql, qr)+qry(t[p].r,
            m+1, r, ql, qr);
    }
    int qry(int l, int r) const { return qry(rt[r], 1,
        n, l, r); }
};
