#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct Exgcd {
    using i128=__int128_t;
    struct Result { i128 g,x,y; };
    static Result solve(long long a, long long b) {
        i128 aa=a,bb=b;
        i128 r=aa<0?-aa:aa, s=bb<0?-bb:bb;
        i128 x=1,y=0,u=0,v=1;
        while(s) {
            i128 q=r/s;
            i128 nr=r-q*s, nx=x-q*u, ny=y-q*v;
            r=s; s=nr; x=u; u=nx; y=v; v=ny;
        }
        return {r,aa<0?-x:x,bb<0?-y:y};
    }
    static i128 norm(i128 a, i128 m) {
        a%=m; return a<0?a+m:a;
    }
    static optional<long long> inverse(long long a,
                                        long long m) {
        assert(m>0);
        auto [g,x,y]=solve(a,m);
        if(g!=1) return nullopt;
        return (long long)norm(x,m);
    }
};
