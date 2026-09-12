#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct SOSDP {
    template<class T>
    static void run(vector<T>& f,int b,
        bool sup=false,bool inv=false) {
        assert(0<=b && b<=30);
        int n=1<<b;
        assert(f.size()==size_t(n)+1);
        for(int i=0;i<b;++i) {
            int bit=1<<i;
            for(int m=0;m<n;++m) if(!(m&bit)) {
                int u=m+1,v=(m|bit)+1;
                if(sup) swap(u,v);
                if(inv) f[v]-=f[u];
                else f[v]+=f[u];
            }
        }
    }
};
