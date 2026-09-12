#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct NTT {
    static constexpr int mod=998244353, root=3;
    static int power(int a, int e) {
        int r=1;
        for(;e;e>>=1,a=(long long)a*a%mod)
            if(e&1) r=(long long)r*a%mod;
        return r;
    }
    static void transform(vector<int>& a, bool inv) {
        int n=a.size();
        assert(n && !(n&(n-1)) && n<=(1<<23));
        for(int i=1,j=0;i<n;++i) {
            int b=n>>1;
            for(;j&b;b>>=1) j^=b;
            j^=b;
            if(i<j) swap(a[i],a[j]);
        }
        for(int len=2;len<=n;len<<=1) {
            int wlen=power(root,(mod-1)/len);
            if(inv) wlen=power(wlen,mod-2);
            for(int i=0;i<n;i+=len) {
                int w=1;
                for(int j=0;j<len/2;++j) {
                    int u=a[i+j];
                    int v=(long long)a[i+j+len/2]*w%mod;
                    a[i+j]=u+v<mod?u+v:u+v-mod;
                    a[i+j+len/2]=u>=v?u-v:u-v+mod;
                    w=(long long)w*wlen%mod;
                }
            }
        }
        if(inv) {
            int v=power(n,mod-2);
            for(int& x:a) x=(long long)x*v%mod;
        }
    }
    static vector<int> multiply(vector<int> a,
                                vector<int> b) {
        if(a.size()<=1 || b.size()<=1) return {0};
        a.erase(a.begin()); b.erase(b.begin());
        size_t need=a.size()+b.size()-1;
        assert(need<=(1<<23));
        int n=1; while(n<(int)need) n<<=1;
        for(int& x:a) { x%=mod; if(x<0) x+=mod; }
        for(int& x:b) { x%=mod; if(x<0) x+=mod; }
        a.resize(n); b.resize(n);
        transform(a,false); transform(b,false);
        for(int i=0;i<n;++i)
            a[i]=(long long)a[i]*b[i]%mod;
        transform(a,true); a.resize(need);
        a.insert(a.begin(),0); return a;
    }
};
