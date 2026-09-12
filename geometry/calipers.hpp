#pragma once
#include "basic.hpp"
#include <cassert>
using namespace std;

struct Calipers {
    static Geo::ld diameter2(
        const vector<Geo::P>& h) {
        using namespace Geo;
        int n=(int)h.size()-1;
        if(n<=1) return 0;
        if(n==2) return norm2(h[1]-h[2]);
        auto nxt=[&](int i) {
            return i==n?1:i+1;
        };
        ld ans=0; int j=2;
        for(int i=1;i<=n;++i) {
            int k=nxt(i);
            while(cross(h[k]-h[i],
                h[nxt(j)]-h[j])>eps)
                j=nxt(j);
            ans=max({ans,norm2(h[i]-h[j]),
                norm2(h[k]-h[j])});
        }
        return ans;
    }
};
