#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct KMP {
    static vector<int> prefix(const string& s) {
        int n=s.size();
        vector<int> pi(n+1);
        for(int i=2,j=0;i<=n;++i) {
            while(j && s[i-1]!=s[j]) j=pi[j];
            if(s[i-1]==s[j]) ++j;
            pi[i]=j;
        }
        return pi;
    }
    static vector<int> match(const string& t,
        const string& p) {
        int n=t.size(),m=p.size();
        assert(m>=1);
        auto pi=prefix(p);
        vector<int> pos(1);
        for(int i=1,j=0;i<=n;++i) {
            while(j && t[i-1]!=p[j]) j=pi[j];
            if(t[i-1]==p[j]) ++j;
            if(j==m) {
                pos.push_back(i-m+1);
                j=pi[j];
            }
        }
        return pos;
    }
};
