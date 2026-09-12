#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct Matrix {
    using ll=long long;
    int n; ll mod;
    vector<vector<ll>> a;
    Matrix(int n, ll mod, bool id=false):
        n(n),mod(mod),a(n+1,vector<ll>(n+1)) {
        assert(mod>0);
        if(id) for(int i=1;i<=n;++i) a[i][i]=1%mod;
    }
    Matrix operator*(const Matrix& b) const {
        assert(n==b.n && mod==b.mod);
        Matrix c(n,mod);
        for(int i=1;i<=n;++i)
            for(int k=1;k<=n;++k) if(a[i][k])
                for(int j=1;j<=n;++j)
                    c.a[i][j]=((__int128)a[i][k]*
                        b.a[k][j]+c.a[i][j])%mod;
        return c;
    }
    Matrix power(uint64_t e) const {
        Matrix b=*this, r(n,mod,true);
        for(;e;e>>=1,b=b*b) if(e&1) r=r*b;
        return r;
    }
};
