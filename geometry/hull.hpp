#pragma once
#include "basic.hpp"
#include <cassert>
using namespace std;

struct Hull {
    static vector<Geo::P> build(vector<Geo::P> p) {
        using namespace Geo;
        sort(p.begin()+1,p.end());
        auto last=unique(p.begin()+1,p.end());
        p.erase(last,p.end());
        int n=(int)p.size()-1;
        if(n<=1) return p;
        vector<P> h(2*n+1); int k=0;
        for(int i=1;i<=n;++i) {
            while(k>=2 &&
                sgn(cross(h[k-1],h[k],p[i]))<=0) --k;
            h[++k]=p[i];
        }
        int t=k+1;
        for(int i=n-1;i>=1;--i) {
            while(k>=t &&
                sgn(cross(h[k-1],h[k],p[i]))<=0) --k;
            h[++k]=p[i];
        }
        h.resize(k); return h;
    }
};
