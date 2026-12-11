#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct SuffixArray {
    int n;
    vector<int> sa,rk,lcp;
    SuffixArray(const string& s):n(s.size()),
        sa(n+1),rk(n+1),lcp(n+1) {
        if(!n) return;
        int m=max(n,256);
        vector<int> cnt(m+1),id(n+1),nrk(n+1);
        for(int i=1;i<=n;++i) {
            rk[i]=(unsigned char)s[i-1]+1;
            ++cnt[rk[i]];
        }
        for(int i=1;i<=m;++i) cnt[i]+=cnt[i-1];
        for(int i=n;i>=1;--i) sa[cnt[rk[i]]--]=i;
        for(int k=1;k<n;k<<=1) {
            int p=0;
            for(int i=n-k+1;i<=n;++i) id[++p]=i;
            for(int i=1;i<=n;++i)
                if(sa[i]>k) id[++p]=sa[i]-k;
            fill(cnt.begin(),cnt.begin()+m+1,0);
            for(int i=1;i<=n;++i) ++cnt[rk[i]];
            for(int i=1;i<=m;++i) cnt[i]+=cnt[i-1];
            for(int i=n;i>=1;--i)
                sa[cnt[rk[id[i]]]--]=id[i];
            nrk[sa[1]]=p=1;
            for(int i=2;i<=n;++i) {
                int a=sa[i-1],b=sa[i];
                int ra=a+k<=n?rk[a+k]:0;
                int rb=b+k<=n?rk[b+k]:0;
                if(rk[a]!=rk[b] || ra!=rb) ++p;
                nrk[b]=p;
            }
            rk.swap(nrk);
            if(p==n) break;
            m=p;
        }
        for(int i=1;i<=n;++i) rk[sa[i]]=i;
        for(int i=1,h=0;i<=n;++i) {
            if(rk[i]==1) { h=0; continue; }
            int j=sa[rk[i]-1];
            if(h) --h;
            while(i+h<=n && j+h<=n &&
                s[i+h-1]==s[j+h-1]) ++h;
            lcp[rk[i]]=h;
        }
    }
};
