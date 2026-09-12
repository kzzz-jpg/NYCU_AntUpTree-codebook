#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct DynamicHull {
    using ll=long long;
    using I=__int128_t;
    struct P { ll x,y; };
    struct Chain {
        map<ll,ll> h;
        I turn(P a,P b,P c) const {
            return I(b.x-a.x)*(c.y-a.y)-
                I(b.y-a.y)*(c.x-a.x);
        }
        using It=map<ll,ll>::const_iterator;
        P pt(It it) const {
            return {it->first,it->second};
        }
        bool above(P p) const {
            auto b=h.lower_bound(p.x);
            if(b!=h.end() && b->first==p.x)
                return p.y>=b->second;
            if(b==h.begin() || b==h.end())
                return false;
            return turn(pt(prev(b)),pt(b),p)>=0;
        }
        void add(P p) {
            if(above(p)) return;
            auto it=
                h.insert_or_assign(p.x,p.y).first;
            while(it!=h.begin()) {
                auto b=prev(it);
                if(b==h.begin() ||
                    turn(pt(prev(b)),pt(b),p)>0) break;
                h.erase(b);
            }
            while(next(it)!=h.end()) {
                auto b=next(it),c=next(b);
                if(c==h.end() ||
                    turn(p,pt(b),pt(c))>0) break;
                h.erase(b);
            }
        }
    } lo,hi;
    void add(P p) { lo.add(p); hi.add({p.x,-p.y}); }
    bool contains(P p) const {
        return lo.above(p) && hi.above({p.x,-p.y});
    }
};
