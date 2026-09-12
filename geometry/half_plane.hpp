#pragma once
#include "basic.hpp"
#include <cassert>
using namespace std;

struct HalfPlane {
    using P=Geo::P; using ld=Geo::ld;
    struct L {
        P p,v; ld ang;
        L(P a,P b):p(a),v(b-a) {
            assert(Geo::len(v)>0);
            v=v/Geo::len(v); ang=atan2l(v.y,v.x);
        }
        bool out(P q) const {
            return Geo::cross(v,q-p)<-Geo::eps;
        }
    };
    static vector<P> solve(vector<L> a,ld B) {
        using namespace Geo;
        assert(B>0);
        // a[0] is a dummy line.
        a.emplace_back(P{-B,-B},P{B,-B});
        a.emplace_back(P{B,-B},P{B,B});
        a.emplace_back(P{B,B},P{-B,B});
        a.emplace_back(P{-B,B},P{-B,-B});
        sort(a.begin()+1,a.end(),
            [](const L& x,const L& y) {
            return x.ang<y.ang;
        });
        auto meet=[](const L& x,const L& y) {
            return x.p+x.v*(cross(y.p-x.p,y.v)/
                cross(x.v,y.v));
        };
        deque<L> q;
        for(int i=1;i<(int)a.size();++i) {
            L z=a[i];
            if(!q.empty() &&
               fabsl(cross(q.back().v,z.v))<=eps &&
               dot(q.back().v,z.v)>0) {
                if(!z.out(q.back().p)) continue;
                q.pop_back();
            }
            while(q.size()>1 &&
                z.out(meet(q[q.size()-2],q.back())))
                q.pop_back();
            while(q.size()>1 &&
                z.out(meet(q[0],q[1]))) q.pop_front();
            if(!q.empty() &&
                fabsl(cross(q.back().v,z.v))<=eps)
                return vector<P>(1);
            q.push_back(z);
        }
        while(q.size()>2 && q.front().out(
            meet(q[q.size()-2],q.back())))
            q.pop_back();
        while(q.size()>2 &&
            q.back().out(meet(q[0],q[1]))) q.pop_front();
        vector<P> p(1);
        if(q.size()<3) return p;
        for(int i=0;i<(int)q.size();++i) {
            int j=(i+1)%(int)q.size();
            if(fabsl(cross(q[i].v,q[j].v))<=eps)
                return vector<P>(1);
            p.push_back(meet(q[i],q[j]));
        }
        if(area2(p)<=eps) return vector<P>(1);
        return p;
    }
};
