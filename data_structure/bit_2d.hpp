#pragma once
#include <bits/stdc++.h>
using namespace std;

struct BIT2D {
    using ll=long long;
    int n,m;
    vector<vector<ll>> t;
    BIT2D(int n, int m) :  n(n), m(m), t(n+1,
        vector<ll>(m+1)) {}
    void add(int x,int y,ll v) {
        for(int i=x;i<=n;i+=i&-i)
            for(int j=y;j<=m;j+=j&-j) t[i][j]+=v;
    }
    ll sum(int x,int y) const {
        ll s=0;
        for(int i=x;i;i-=i&-i)
            for(int j=y;j;j-=j&-j) s+=t[i][j];
        return s;
    }
    ll qry(int xl,int xr,int yl,int yr) const {
        return sum(xr, yr)-sum(xl-1, yr)-sum(xr,
            yl-1)+sum(xl-1, yl-1);
    }
};
