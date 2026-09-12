#pragma once
#include "basic.hpp"
#include <cassert>
using namespace std;

struct Triangulation {
    static vector<array<int,3>> build(
        vector<Geo::P> p) {
        using namespace Geo;
        int n=(int)p.size()-1;
        assert(n>=3 && sgn(area2(p))!=0);
        vector<int> l(n+1),r(n+1),live(n+1,1);
        bool ccw=area2(p)>0;
        for(int i=1;i<=n;++i) {
            l[i]=i==1?n:i-1; r[i]=i==n?1:i+1;
            if(!ccw) swap(l[i],r[i]);
        }
        auto ear=[&](int i) {
            if(!live[i]) return false;
            int a=l[i],b=r[i];
            if(sgn(cross(p[a],p[i],p[b]))<=0)
                return false;
            for(int j=1;j<=n;++j)
                if(live[j] && j!=a && j!=i &&
                   j!=b &&
                   sgn(cross(p[a],p[i],p[j]))>=0 &&
                   sgn(cross(p[i],p[b],p[j]))>=0 &&
                   sgn(cross(p[b],p[a],p[j]))>=0) return false;
            return true;
        };
        queue<int> q;
        for(int i=1;i<=n;++i) if(ear(i)) q.push(i);
        vector<array<int,3>> ans(1);
        int left=n;
        while(left>3) {
            assert(!q.empty());
            int i=q.front(); q.pop();
            if(!ear(i)) continue;
            int a=l[i],b=r[i];
            ans.push_back({a,i,b});
            live[i]=0; --left;
            r[a]=b; l[b]=a;
            if(ear(a)) q.push(a);
            if(ear(b)) q.push(b);
        }
        for(int i=1;i<=n;++i) if(live[i]) {
            ans.push_back({l[i],i,r[i]}); break;
        }
        return ans;
    }
};
