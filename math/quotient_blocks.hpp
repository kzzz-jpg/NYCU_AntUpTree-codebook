#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct QuotientBlocks {
    using ll=long long;
    template<class F> static void run(ll n, F f) {
        assert(n>=0);
        for(ll l=1;l<=n;) {
            ll q=n/l, r=n/q;
            f(l,r,q);
            if(r==n) break; // Avoid LLONG_MAX+1.
            l=r+1;
        }
    }
    template<class F> static void run(ll n,ll m,F f) {
        assert(n>=0 && m>=0);
        ll end=min(n,m);
        for(ll l=1;l<=end;) {
            ll qn=n/l, qm=m/l;
            ll r=min(n/qn,m/qm);
            f(l,r,qn,qm);
            if(r==end) break;
            l=r+1;
        }
    }
};
