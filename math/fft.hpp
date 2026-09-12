#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct FFT {
    using C=complex<double>;
    static void transform(vector<C>& a, bool inv) {
        int n=a.size();
        assert(n && !(n&(n-1)));
        for(int i=1,j=0;i<n;++i) {
            int b=n>>1;
            for(;j&b;b>>=1) j^=b;
            j^=b;
            if(i<j) swap(a[i],a[j]);
        }
        const double pi=acos(-1.0);
        for(int len=2;len<=n;len<<=1) {
            C step=polar(1.0,(inv?-2:2)*pi/len);
            for(int i=0;i<n;i+=len) {
                C w=1;
                for(int j=0;j<len/2;++j) {
                    C u=a[i+j],v=a[i+j+len/2]*w;
                    a[i+j]=u+v; a[i+j+len/2]=u-v;
                    w*=step;
                }
            }
        }
        if(inv) for(C& x:a) x/=n;
    }
    static vector<long long> multiply(
        const vector<long long>& a,
        const vector<long long>& b) {
        if(a.size()<=1 || b.size()<=1) return {0};
        size_t need=a.size()+b.size()-3;
        assert(need<=(1<<26));
        int n=1; while(n<(int)need) n<<=1;
        vector<C> fa(n),fb(n);
        for(int i=1;i<(int)a.size();++i) fa[i-1]=a[i];
        for(int i=1;i<(int)b.size();++i) fb[i-1]=b[i];
        transform(fa,false); transform(fb,false);
        for(int i=0;i<n;++i) fa[i]*=fb[i];
        transform(fa,true);
        vector<long long> out(need+1);
        for(int i=0;i<(int)need;++i)
            out[i+1]=llround(fa[i].real());
        return out;
    }
};
