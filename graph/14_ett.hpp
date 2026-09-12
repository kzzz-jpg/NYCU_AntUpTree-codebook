#pragma once
#include "common.hpp"

struct ETT {
    struct N {
        int l=0,r=0,p=0,sz=1,cnt=0;
        uint32_t pri=0;
        ll v=0,sum=0,tag=0;
        bool self=false;
    };
    int n;
    vector<N> t;
    vector<int> spare;
    map<pair<int,int>,pair<int,int>> ed;
    mt19937 rng;
    ETT(int n): n(n),t(n+1),rng(712367821) {
        t[0].sz=0;
        for (int u=1; u<=n; ++u)
            t[u].pri=rng(),t[u].self=true,t[u].cnt=1;
    }
    int node() {
        int x;
        if (spare.empty()) x=t.size(),t.push_back(N{});
        else x=spare.back(),spare.pop_back(),t[x]=N{};
        t[x].pri=rng(); return x;
    }
    void pull(int x) {
        int l=t[x].l,r=t[x].r;
        t[x].sz=t[l].sz+t[r].sz+1;
        t[x].cnt=t[l].cnt+t[r].cnt+t[x].self;
        t[x].sum=t[l].sum+t[r].sum+t[x].v;
        if (l) t[l].p=x;
        if (r) t[r].p=x;
    }
    void apply(int x,ll d) {
        if (!x) return;
        if (t[x].self) t[x].v+=d;
        t[x].sum+=d*t[x].cnt; t[x].tag+=d;
    }
    void push(int x) {
        if (!t[x].tag) return;
        apply(t[x].l,t[x].tag); apply(t[x].r,t[x].tag);
        t[x].tag=0;
    }
    int merge(int a,int b) {
        if (!a || !b) {
            int x=a?a:b; if (x) t[x].p=0;
            return x;
        }
        if (t[a].pri>t[b].pri) {
            push(a); t[a].r=merge(t[a].r,b);
            pull(a); t[a].p=0; return a;
        }
        push(b); t[b].l=merge(a,t[b].l);
        pull(b); t[b].p=0; return b;
    }
    pair<int,int> split(int x,int k) {
        if (!x) return {0,0};
        push(x);
        if (t[t[x].l].sz>=k) {
            auto [a,b]=split(t[x].l,k);
            t[x].l=b; pull(x); t[x].p=0;
            return {a,x};
        }
        auto [a,b]=split(t[x].r,k-t[t[x].l].sz-1);
        t[x].r=a; pull(x); t[x].p=0;
        return {x,b};
    }
    int root(int x) {
        while (t[x].p) x=t[x].p;
        return x;
    }
    int pos(int x) {
        int k=t[t[x].l].sz+1;
        while (t[x].p) {
            int p=t[x].p;
            if (t[p].r==x) k+=t[t[p].l].sz+1;
            x=p;
        }
        return k;
    }
    int reroot(int u) {
        int r=root(u),k=pos(u);
        auto [a,b]=split(r,k-1); return merge(b,a);
    }
    bool connected(int u,int v) { return root(u)==root(v); }
    bool link(int u,int v) {
        if (connected(u,v)) return false;
        if (u>v) swap(u,v);
        int a=reroot(u),b=reroot(v),x=node(),y=node();
        ed[{u,v}]={x,y};
        merge(merge(merge(a,x),b),y); return true;
    }
    bool cut(int u,int v) {
        if (u>v) swap(u,v);
        auto it=ed.find({u,v});
        if (it==ed.end()) return false;
        auto [x,y]=it->second;
        int r=root(x),a=pos(x),b=pos(y);
        if (a>b) swap(a,b),swap(x,y);
        auto [ab,c]=split(r,b);
        auto [mid,ey]=split(ab,b-1);
        auto [ax,bt]=split(mid,a);
        auto [at,ex]=split(ax,a-1);
        merge(at,c);
        (void)bt; (void)ex; (void)ey;
        spare.push_back(x); spare.push_back(y);
        ed.erase(it); return true;
    }
    void set(int u,ll v) {
        vector<int> st;
        for (int x=u; x; x=t[x].p) st.push_back(x);
        for (auto it=st.rbegin(); it!=st.rend(); ++it) push(*it);
        t[u].v=v;
        for (int x=u; x; x=t[x].p) pull(x);
    }
    void add(int u,ll d) { apply(root(u),d); }
    ll sum(int u) { return t[root(u)].sum; }
    int size(int u) { return t[root(u)].cnt; }
};
