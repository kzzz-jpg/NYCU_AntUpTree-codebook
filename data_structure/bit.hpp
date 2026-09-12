#pragma once
#include <bits/stdc++.h>
using namespace std;

struct BIT {
    using ll=long long;
    int n;
    vector<ll> t;
    BIT(int n): n(n), t(n+1) {}
    void add(int x, ll v) {
        for(; x<=n; x+=x&-x) t[x]+=v;
    }
    ll sum(int r) const {
        ll s=0;
        for(; r; r-=r&-r) s+=t[r];
        return s;
    }
    ll qry(int l, int r) const {
        return sum(r)-sum(l-1);
    }
    int lower_bound(ll k) const {
        if(k<=0) return 1;
        int x=0, d=1;
        while(d<=n/2) d*=2;
        for(;d;d/=2) {
            int y=x+d;
            if(y<=n && t[y]<k) { x=y; k-=t[y]; }
        }
        return x+1;
    }
};
