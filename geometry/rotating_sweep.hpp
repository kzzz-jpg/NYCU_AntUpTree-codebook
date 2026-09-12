#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct RotatingSweep {
    using ll=long long; using I=__int128_t;
    struct P { ll x,y; };
    struct E { ll x,y; int a,b; };
    vector<P> p;
    vector<int> ord,pos;
    vector<E> ev;
    RotatingSweep(vector<P> p):p(p) {
        int n=(int)p.size()-1;
        ord.resize(n+1); pos.resize(n+1);
        iota(ord.begin()+1,ord.end(),1);
        sort(ord.begin()+1,ord.end(),
            [&](int a,int b) {
            return p[a].y!=p[b].y ?
                p[a].y<p[b].y : p[a].x<p[b].x;
        });
        for(int i=1;i<=n;++i) pos[ord[i]]=i;
        ev.push_back({0,0,0,0});
        for(int a=1;a<=n;++a) for(int b=a+1;b<=n;++b) {
            ll x=p[b].x-p[a].x, y=p[b].y-p[a].y;
            assert(x || y);
            if(y<0 || (y==0 && x<0))
                x=-x,y=-y;
            ev.push_back({x,y,a,b});
        }
        sort(ev.begin()+1,ev.end(),[](E a,E b) {
            return I(a.x)*b.y-I(a.y)*b.x>0;
        });
    }
    template<class F> void run(F f) {
        for(int l=1,r;l<(int)ev.size();l=r+1) {
            r=l;
            while(r+1<(int)ev.size() &&
                I(ev[l].x)*ev[r+1].y==
                I(ev[l].y)*ev[r+1].x) ++r;
            for(int i=l;i<=r;++i) {
                int a=ev[i].a,b=ev[i].b;
                assert(abs(pos[a]-pos[b])==1);
                swap(ord[pos[a]],ord[pos[b]]);
                swap(pos[a],pos[b]);
            }
            f(l,r); // After this direction.
        }
    }
};
