#pragma once
#include <bits/stdc++.h>
using namespace std;

struct LazySeg {
    using ll = long long;
    int n;
    vector<ll> s, tag, inc;
    vector<bool> has;
    LazySeg(const vector<ll>& a): n(int(a.size())-1),
        s(4*n),tag(4*n),inc(4*n),has(4*n) {
        build(1,1,n,a);
    }
    void pull(int p) { s[p]=s[p*2]+s[p*2+1]; }
    void build(int p,int l,int r,const vector<ll>& a) {
        if (l==r) { s[p]=a[l]; return; }
        int m=(l+r)/2;
        build(p*2,l,m,a); build(p*2+1,m+1,r,a); pull(p);
    }
    void apply(int p,int len,ll v,bool set) {
        if (set) {
            s[p]=v*len; tag[p]=v; inc[p]=0; has[p]=true;
        } else { s[p]+=v*len; inc[p]+=v; }
    }
    void push(int p,int l,int r) {
        int m=(l+r)/2;
        if (has[p]) {
            apply(p*2,m-l+1,tag[p],true);
            apply(p*2+1,r-m,tag[p],true);
            has[p]=false;
        }
        apply(p*2,m-l+1,inc[p],false);
        apply(p*2+1,r-m,inc[p],false); inc[p]=0;
    }
    void upd(int p,int l,int r,int ql,int qr,ll v,bool set) {
        if (qr<l || r<ql) return;
        if (ql<=l && r<=qr) {
            apply(p,r-l+1,v,set); return;
        }
        push(p,l,r); int m=(l+r)/2;
        upd(p*2,l,m,ql,qr,v,set);
        upd(p*2+1,m+1,r,ql,qr,v,set); pull(p);
    }
    ll qry(int p,int l,int r,int ql,int qr) {
        if (qr<l || r<ql) return 0;
        if (ql<=l && r<=qr) return s[p];
        push(p,l,r); int m=(l+r)/2;
        return qry(p*2,l,m,ql,qr)+qry(p*2+1,m+1,r,ql,qr);
    }
    void set(int l,int r,ll v) { upd(1,1,n,l,r,v,true); }
    void add(int l,int r,ll v) { upd(1,1,n,l,r,v,false); }
    ll qry(int l,int r) { return qry(1,1,n,l,r); }
};
