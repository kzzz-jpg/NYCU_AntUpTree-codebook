#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

namespace Geo {
using ld=long double;
const ld eps=1e-10L;
int sgn(ld x) { return (x>eps)-(x<-eps); }
struct P {
    ld x=0,y=0;
    P operator+(P b) const { return {x+b.x,y+b.y}; }
    P operator-(P b) const { return {x-b.x,y-b.y}; }
    P operator*(ld k) const { return {x*k,y*k}; }
    P operator/(ld k) const { return {x/k,y/k}; }
    bool operator<(P b) const {
        return x!=b.x ? x<b.x : y<b.y;
    }
    bool operator==(P b) const {
        return x==b.x && y==b.y;
    }
};
ld dot(P a,P b) { return a.x*b.x+a.y*b.y; }
ld cross(P a,P b) { return a.x*b.y-a.y*b.x; }
ld cross(P a,P b,P c) { return cross(b-a,c-a); }
ld norm2(P a) { return dot(a,a); }
ld len(P a) { return sqrtl(norm2(a)); }
P rot(P a,ld t) {
    return {a.x*cosl(t)-a.y*sinl(t),
            a.x*sinl(t)+a.y*cosl(t)};
}
bool onSeg(P p,P a,P b) {
    return !sgn(cross(a,b,p)) &&
        sgn(dot(p-a,p-b))<=0;
}
bool segInter(P a,P b,P c,P d) {
    int x=sgn(cross(a,b,c)), y=sgn(cross(a,b,d));
    int z=sgn(cross(c,d,a)), w=sgn(cross(c,d,b));
    return (x*y<0 && z*w<0) || onSeg(c,a,b) ||
        onSeg(d,a,b) || onSeg(a,c,d) ||
        onSeg(b,c,d);
}
optional<P> lineInter(P a,P b,P c,P d) {
    ld v=cross(b-a,d-c);
    if(!sgn(v)) return nullopt;
    return a+(b-a)*(cross(c-a,d-c)/v);
}
P project(P p,P a,P b) {
    assert(norm2(b-a)>0);
    return a+(b-a)*(dot(p-a,b-a)/norm2(b-a));
}
ld segDist(P p,P a,P b) {
    if(a==b) return len(p-a);
    ld t=clamp(dot(p-a,b-a)/norm2(b-a),ld(0),ld(1));
    return len(p-(a+(b-a)*t));
}
ld area2(const vector<P>& p) {
    int n=(int)p.size()-1; ld s=0;
    for(int i=1;i<=n;++i)
        s+=cross(p[i],p[i==n?1:i+1]);
    return s;
}
int inPoly(const vector<P>& p,P q) {
    int n=(int)p.size()-1,w=0;
    for(int i=1;i<=n;++i) {
        P a=p[i],b=p[i==n?1:i+1];
        if(onSeg(q,a,b)) return 0;
        int k=sgn(cross(a,b,q));
        if(a.y<=q.y && b.y>q.y && k>0) ++w;
        if(a.y>q.y && b.y<=q.y && k<0) --w;
    }
    return w?1:-1;
}
}
