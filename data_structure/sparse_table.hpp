#pragma once
#include <bits/stdc++.h>
using namespace std;

struct SparseTable {
    using ll=long long;
    int n;
    vector<int> lg;
    vector<vector<ll>> t;
    SparseTable(const vector<ll>& a) :
        n(int(a.size())-1), lg(n+1) {
        assert(n>0);
        for(int i=2;i<=n;++i) lg[i]=lg[i/2]+1;
        t.resize(lg[n]+1); t[0]=a;
        for(int k=1;k<=lg[n];++k) {
            int len=1<<k; t[k].resize(n-len+2);
            for(int i=1; i+len-1<=n; ++i)
                t[k][i]=min(t[k-1][i],
                t[k-1][i+len/2]);
        }
    }
    ll qry(int l,int r) const {
        assert(1<=l && l<=r && r<=n);
        int k=lg[r-l+1]; return min(t[k][l],
            t[k][r-(1<<k)+1]);
    }
};
