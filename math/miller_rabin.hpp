#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct MillerRabin {
    using u64=uint64_t;
    using u128=__uint128_t;
    static u64 mul(u64 a, u64 b, u64 m) {
        return (u128)a*b%m;
    }
    static u64 power(u64 a, u64 e, u64 m) {
        u64 r=1%m;
        for(;e;e>>=1,a=mul(a,a,m))
            if(e&1) r=mul(r,a,m);
        return r;
    }
    static bool prime(u64 n) {
        if(n<2) return false;
        for(u64 p:{2,3,5,7,11,13,17,19,23,29,31,37}) {
            if(n%p==0) return n==p;
        }
        u64 d=n-1; int s=0;
        while(!(d&1)) d>>=1,++s;
        for(u64 a:{2ULL,325ULL,9375ULL,28178ULL,
                   450775ULL,9780504ULL,1795265022ULL}) {
            if(a%n==0) continue;
            u64 x=power(a%n,d,n);
            if(x==1 || x==n-1) continue;
            bool ok=false;
            for(int r=1;r<s;++r) {
                x=mul(x,x,n);
                if(x==n-1) { ok=true; break; }
            }
            if(!ok) return false;
        }
        return true;
    }
};
