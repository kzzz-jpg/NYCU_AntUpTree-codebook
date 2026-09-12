#pragma once
#include "exgcd.hpp"
#include <cassert>
using namespace std;

// Requires Exgcd. Non-coprime moduli supported.
struct CRT : Exgcd {
    enum Status { OK, NO_SOLUTION, OVERFLOW };
    long long r=0,m=1;
    Status add(long long a, long long b) {
        assert(b>0);
        auto [g,x,y]=solve(m,b);
        i128 d=norm(a,b)-r;
        if(d%g) return NO_SOLUTION;
        i128 lcm=(i128)(m/g)*b;
        if(lcm>LLONG_MAX) return OVERFLOW;
        i128 k=norm((d/g)*x,b/g);
        r=(long long)norm(r+(i128)m*k,lcm);
        m=(long long)lcm;
        return OK;
    }
};
