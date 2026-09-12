#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct DigitDP {
    using ull=unsigned long long;
    int n,st,m;
    vector<int> d;
    vector<vector<ull>> f;
    vector<vector<char>> vis;
    DigitDP(int n,int st=1):n(n),st(st),m(0) {
        assert(n>=1 && n<=INT_MAX/2);
        assert(1<=st && st<=n);
    }
    int go(int s,int v) const {
        return (s-1+v)%n+1;
    }
    bool ok(int s,bool /*started*/) const {
        return s==1; // Includes zero.
    }
    ull dfs(int i,int s,bool tight,bool started) {
        if(i>m) return ok(s,started)?1:0;
        int k=2*s-(started?0:1);
        if(!tight && vis[i][k]) return f[i][k];
        int hi=tight?d[i]:9;
        ull ans=0;
        for(int v=0;v<=hi;++v) {
            bool z=started || v!=0;
            int ns=z?go(s,v):st;
            assert(0<=ns && ns<=n);
            if(ns==0) continue;
            ans+=dfs(i+1,ns,tight && v==hi,z);
        }
        if(!tight) {
            vis[i][k]=1; f[i][k]=ans;
        }
        return ans;
    }
    ull count(long long x) {
        if(x<0) return 0;
        string t=to_string(x);
        m=t.size(); d.resize(m+1);
        for(int i=1;i<=m;++i) d[i]=t[i-1]-'0';
        f.assign(m+1,vector<ull>(2*n+1));
        vis.assign(m+1,vector<char>(2*n+1));
        return dfs(1,st,true,false);
    }
    ull range(long long l,long long r) {
        assert(0<=l && l<=r);
        ull hi=count(r),lo=count(l-1);
        return hi-lo;
    }
};
