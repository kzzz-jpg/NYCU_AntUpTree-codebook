#pragma once
#include <bits/stdc++.h>
using namespace std;

struct KDTree {
    using ll=long long;
    using i128=__int128_t;
    static constexpr i128 inf=i128(1)<<126;
    struct Point { ll x,y,w; int id; };
    struct Node { Point p; int l=0, r=0; ll xl, xr,
        yl, yr, s; };
    vector<Node> t=vector<Node>(1);
    int rt;
    KDTree(vector<Point> a) { assert(!a.empty());
        rt=build(a, 1, int(a.size())-1, 0); }
    int build(vector<Point>& a, int l, int r, int d) {
        if(l>r) return 0;
        int m=(l+r)/2;
        nth_element(a.begin()+l, a.begin()+m,
            a.begin()+r+1, [&](Point a, Point b){
            return d ? a.y<b.y : a.x<b.x;
        });
        int p=t.size(); auto v=a[m];
        t.push_back({v,0,0,v.x,v.x,v.y,v.y,v.w});
        int x=build(a, l, m-1, d^1), y=build(a, m+1,
            r, d^1);
        t[p].l=x; t[p].r=y;
        for(int q:{x,y}) if(q) {
            t[p].xl=min(t[p].xl, t[q].xl);
                t[p].xr=max(t[p].xr, t[q].xr);
            t[p].yl=min(t[p].yl, t[q].yl);
                t[p].yr=max(t[p].yr, t[q].yr);
            t[p].s+=t[q].s;
        }
        return p;
    }
    static i128 sq(i128 x) { return x*x; }
    i128 bound(int p,ll x,ll y) const {
        if(!p) return inf;
        auto& a=t[p];
        i128 dx=max({i128(a.xl)-x, i128(0),
            i128(x)-a.xr});
        i128 dy=max({i128(a.yl)-y, i128(0),
            i128(y)-a.yr});
        return sq(dx)+sq(dy);
    }
    void near(int p, ll x, ll y, int ban, i128& ans)
        const {
        if(!p || bound(p,x,y)>=ans) return;
        auto& a=t[p];
        if(a.p.id!=ban) ans=min(ans,
            sq(i128(x)-a.p.x)+sq(i128(y)-a.p.y));
        int l=a.l,r=a.r;
        if(bound(l,x,y)>bound(r,x,y)) swap(l,r);
        near(l,x,y,ban,ans); near(r,x,y,ban,ans);
    }
    i128 nearest(ll x,ll y,int ban=-1) const {
        i128 ans=inf; near(rt, x, y, ban, ans); return
            ans;
    }
    ll qry(int p,ll xl,ll xr,ll yl,ll yr) const {
        if(!p) return 0;
        auto& a=t[p];
        if(a.xr<xl  ||  xr<a.xl  ||  a.yr<yl  ||
            yr<a.yl) return 0;
        if(xl<=a.xl  &&  a.xr<=xr  &&  yl<=a.yl  &&
            a.yr<=yr) return a.s;
        ll ans=(xl<=a.p.x  &&  a.p.x<=xr  &&
            yl<=a.p.y  &&  a.p.y<=yr) ? a.p.w : 0;
        return ans+qry(a.l, xl, xr, yl, yr)+qry(a.r,
            xl, xr, yl, yr);
    }
    ll qry(ll xl,ll xr,ll yl,ll yr) const {
        if(xl>xr || yl>yr) return 0;
        return qry(rt,xl,xr,yl,yr);
    }
};
