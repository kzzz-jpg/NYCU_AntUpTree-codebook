#pragma once
#include "miller_rabin.hpp"
#include <cassert>
using namespace std;

// Requires MillerRabin.
struct PollardRho : MillerRabin {
    mt19937_64 rng;
    PollardRho(u64 seed=chrono::steady_clock::now()
        .time_since_epoch().count()):rng(seed) {}
    u64 divisor(u64 n) {
        if(n%2==0) return 2;
        if(n%3==0) return 3;
        while(true) {
            u64 c=rng()%(n-1)+1, x=rng()%(n-2)+2;
            u64 y=x, d=1;
            auto f=[&](u64 v)->u64 {
                return ((u128)mul(v,v,n)+c)%n;
            };
            // Restart to avoid pathological random walks.
            for(int it=0;d==1 && it<1000000;++it) {
                x=f(x); y=f(f(y));
                d=gcd(x>y?x-y:y-x,n);
            }
            if(d>1 && d<n) return d;
        }
    }
    void split(u64 n, vector<u64>& out) {
        if(n==1) return;
        if(prime(n)) { out.push_back(n); return; }
        u64 d=divisor(n);
        split(d,out); split(n/d,out);
    }
    vector<u64> factor(u64 n) {
        assert(n>=1);
        vector<u64> out(1);
        split(n,out); sort(out.begin()+1,out.end());
        return out;
    }
};
