#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Splay {
    using ll=long long;
    struct Node { int ch[2]={0, 0}, fa=0, sz=0; ll
        v=0, s=0, tag=0; bool rev=false; };
    vector<Node> t=vector<Node>(1);
    int rt;
    Splay(vector<ll> a=vector<ll>(1)) {
        assert(!a.empty());
        a.insert(a.begin()+1, 0); a.push_back(0);
            rt=build(a, 1, int(a.size())-1, 0);
    }
    int node(ll v) {
        int p=t.size(); t.push_back({}); t[p].sz=1;
            t[p].v=t[p].s=v; return p;
    }
    void pull(int p) {
        int l=t[p].ch[0],r=t[p].ch[1];
        t[p].sz=t[l].sz+t[r].sz+1;
            t[p].s=t[l].s+t[r].s+t[p].v;
    }
    int build(const vector<ll>& a,int l,int r,int f) {
        if(l>r) return 0;
        int m=(l+r)/2,p=node(a[m]); t[p].fa=f;
        int x=build(a,l,m-1,p),y=build(a,m+1,r,p);
        t[p].ch[0]=x; t[p].ch[1]=y; pull(p); return p;
    }
    void add(int p, ll v) { if(p) { t[p].v+=v;
        t[p].s+=v*t[p].sz; t[p].tag+=v; } }
    void flip(int p) { if(p) { swap(t[p].ch[0],
        t[p].ch[1]); t[p].rev^=1; } }
    void push(int p) {
        for(int q : t[p].ch) { if(t[p].rev) flip(q);
            add(q, t[p].tag); }
        t[p].rev=false; t[p].tag=0;
    }
    void rot(int x) {
        int y=t[x].fa, z=t[y].fa, d=t[y].ch[1]==x,
            b=t[x].ch[d^1];
        if(z) t[z].ch[t[z].ch[1]==y]=x; else rt=x;
        t[x].fa=z; t[x].ch[d^1]=y; t[y].fa=x;
            t[y].ch[d]=b;
        if(b) t[b].fa=y;
        pull(y); pull(x);
    }
    void splay(int x,int g=0) {
        vector<int> v; int p=x;
        while(p!=g) { v.push_back(p); p=t[p].fa; }
        if(g) push(g);
        for(auto it=v.rbegin(); it!=v.rend(); ++it)
            push(*it);
        while(t[x].fa!=g) {
            int y=t[x].fa,z=t[y].fa;
            if(z!=g)
                rot((t[y].ch[1]==x)==(t[z].ch[1]==y) ?
                y : x);
            rot(x);
        }
    }
    int kth(int k) {
        int p=rt;
        while(true) {
            push(p); int s=t[t[p].ch[0]].sz;
            if(k<=s) p=t[p].ch[0];
            else if(k==s+1) return p;
            else { k-=s+1; p=t[p].ch[1]; }
        }
    }
    int expose(int l,int r) {
        int a=kth(l); splay(a);
        int b=kth(r+2); splay(b,a); return t[b].ch[0];
    }
    void fix() { pull(t[rt].ch[1]); pull(rt); }
    int size() const { return t[rt].sz-2; }
    void insert(int i,ll v) {
        expose(i,i-1); int p=node(v),b=t[rt].ch[1];
        t[b].ch[0]=p; t[p].fa=b; fix();
    }
    void erase(int l, int r) { expose(l, r);
        t[t[rt].ch[1]].ch[0]=0; fix(); }
    void reverse(int l, int r) { flip(expose(l, r));
        fix(); }
    void upd(int l, int r, ll v) { add(expose(l, r),
        v); fix(); }
    ll qry(int l,int r) { return t[expose(l,r)].s; }
    ll at(int i) { int p=kth(i+1); splay(p); return
        t[p].v; }
};
