#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct ZAlgo {
    static vector<int> build(const string& s) {
        int n=s.size();
        vector<int> z(n+1);
        if(!n) return z;
        z[1]=n;
        for(int i=2,l=0,r=0;i<=n;++i) {
            if(i<=r) z[i]=min(r-i+1,z[i-l+1]);
            while(i+z[i]<=n &&
                s[z[i]]==s[i+z[i]-1]) ++z[i];
            if(z[i] && i+z[i]-1>r) l=i,r=i+z[i]-1;
        }
        return z;
    }
    static vector<int> match(const string& t,
        const string& p) {
        int n=t.size(),m=p.size();
        assert(m>=1);
        auto z=build(p);
        vector<int> pos(1);
        for(int i=1,l=0,r=0;i<=n;++i) {
            int k=i<=r?min(r-i+1,z[i-l+1]):0;
            while(k<m && i+k<=n &&
                p[k]==t[i+k-1]) ++k;
            if(k && i+k-1>r) l=i,r=i+k-1;
            if(k==m) pos.push_back(i);
        }
        return pos;
    }
};
