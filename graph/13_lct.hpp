#pragma once
#include "common.hpp"

struct LCT {
    struct N {
        int ch[2]{},p=0,sz=1;
        bool rev=false;
        ll v=0,sum=0,mn=0,mx=0,tag=0;
    };
    vector<N> t;
    LCT(int n): t(n+1) {
        t[0].sz=0; t[0].mn=LLONG_MAX; t[0].mx=LLONG_MIN;
    }
    bool root(int x) {
        int p=t[x].p;
        return !p || (t[p].ch[0]!=x && t[p].ch[1]!=x);
    }
    void pull(int x) {
        int l=t[x].ch[0],r=t[x].ch[1];
        t[x].sz=t[l].sz+t[r].sz+1;
        t[x].sum=t[l].sum+t[r].sum+t[x].v;
        t[x].mn=min(t[x].v,min(t[l].mn,t[r].mn));
        t[x].mx=max(t[x].v,max(t[l].mx,t[r].mx));
    }
    void flip(int x) {
        if (!x) return;
        swap(t[x].ch[0],t[x].ch[1]); t[x].rev^=1;
    }
    void apply(int x,ll v) {
        if (!x) return;
        t[x].v+=v; t[x].sum+=v*t[x].sz;
        t[x].mn+=v; t[x].mx+=v; t[x].tag+=v;
    }
    void push(int x) {
        if (t[x].rev) {
            flip(t[x].ch[0]); flip(t[x].ch[1]);
            t[x].rev=false;
        }
        if (t[x].tag) {
            apply(t[x].ch[0],t[x].tag);
            apply(t[x].ch[1],t[x].tag); t[x].tag=0;
        }
    }
    void rot(int x) {
        int y=t[x].p,z=t[y].p,k=t[y].ch[1]==x;
        int b=t[x].ch[k^1];
        if (!root(y)) t[z].ch[t[z].ch[1]==y]=x;
        t[x].p=z; t[x].ch[k^1]=y; t[y].p=x;
        t[y].ch[k]=b; if (b) t[b].p=y;
        pull(y); pull(x);
    }
    void splay(int x) {
        vector<int> st{x};
        for (int y=x; !root(y); ) st.push_back(y=t[y].p);
        for (auto it=st.rbegin(); it!=st.rend(); ++it) push(*it);
        while (!root(x)) {
            int y=t[x].p,z=t[y].p;
            if (!root(y))
                rot((t[y].ch[1]==x)==(t[z].ch[1]==y)?y:x);
            rot(x);
        }
    }
    void access(int x) {
        for (int y=0; x; y=x,x=t[x].p) {
            splay(x); t[x].ch[1]=y; pull(x);
        }
    }
    void makeroot(int x) { access(x); splay(x); flip(x); }
    int findroot(int x) {
        access(x); splay(x); push(x);
        while (t[x].ch[0]) x=t[x].ch[0],push(x);
        splay(x); return x;
    }
    bool connected(int u,int v) {
        return u==v || findroot(u)==findroot(v);
    }
    bool link(int u,int v) {
        makeroot(u);
        if (findroot(v)==u) return false;
        t[u].p=v; return true;
    }
    bool cut(int u,int v) {
        makeroot(u); access(v); splay(v);
        if (t[v].ch[0]!=u || t[u].ch[1]) return false;
        t[v].ch[0]=0; t[u].p=0; pull(v); return true;
    }
    void split(int u,int v) {
        makeroot(u); access(v); splay(v);
    }
    void set(int u,ll v) {
        access(u); splay(u); t[u].v=v; pull(u);
    }
    void add(int u,int v,ll d) { split(u,v); apply(v,d); }
    N query(int u,int v) { split(u,v); return t[v]; }
};
