#pragma once
#include <bits/stdc++.h>
using namespace std;

struct SegOfSeg {
    struct Node { int l=0, r=0, s=0; };
    int n, m;
    vector<int> rt, a;
    vector<Node> t=vector<Node>(1);
    SegOfSeg(const vector<int>& v, int m) :
        n(int(v.size())-1), m(m), rt(4*n), a(v) {
        assert(n && m > 0);
        for (int i=1; i<=n; ++i) { assert(1<=a[i]  &&
            a[i]<=m); upd(1, 1, n, i, a[i], 1); }
    }
    int ins(int p, int l, int r, int x, int v) {
        if (!p) { p=t.size(); t.push_back({}); }
        t[p].s+=v;
        if (l == r) return p;
        int mid=(l+r)/2;
        if (x <= mid) { int q=ins(t[p].l, l, mid, x,
            v); t[p].l=q; }
        else { int q=ins(t[p].r, mid+1, r, x, v);
            t[p].r=q; }
        return p;
    }
    void upd(int p, int l, int r, int x, int y, int v)
        {
        rt[p]=ins(rt[p],1,m,y,v);
        if (l == r) return;
        int mid=(l+r)/2;
        if (x <= mid) upd(p*2, l, mid, x, y, v); else
            upd(p*2+1, mid+1, r, x, y, v);
    }
    void set(int x, int y) {
        assert(1<=x && x<=n && 1<=y && y<=m);
        upd(1, 1, n, x, a[x], -1); upd(1, 1, n, x, y,
            1); a[x]=y;
    }
    void roots(int p, int l, int r, int ql, int qr,
        vector<int>& v) const {
        if (qr<l || r<ql) return;
        if (ql<=l  &&  r<=qr) { v.push_back(rt[p]);
            return; }
        int mid=(l+r)/2;
        roots(p*2, l, mid, ql, qr, v); roots(p*2+1,
            mid+1, r, ql, qr, v);
    }
    int kth(int l, int r, int k) const {
        assert(1<=k && k<=r-l+1);
        vector<int> v; roots(1,1,n,l,r,v);
        int x=1,y=m;
        while (x < y) {
            int c=0, mid=(x+y)/2;
            for(int p:v) c+=t[t[p].l].s;
            if(k<=c) { for(int& p : v) p=t[p].l;
                y=mid; }
            else { k-=c; for(int& p : v) p=t[p].r;
                x=mid+1; }
        }
        return x;
    }
    int less(int l, int r, int x) const {
        if(x<=1) return 0;
        if(x>m) return r-l+1;
        vector<int> v; roots(1,1,n,l,r,v);
        int lo=1,hi=m,ans=0;
        while(lo<hi) {
            int mid=(lo+hi)/2;
            if(x<=mid+1) { for(int& p : v) p=t[p].l;
                hi=mid; }
            else {
                for(int& p : v) { ans+=t[t[p].l].s;
                    p=t[p].r; } lo=mid+1;
            }
        }
        if(lo<x) for(int p:v) ans+=t[p].s;
        return ans;
    }
};
