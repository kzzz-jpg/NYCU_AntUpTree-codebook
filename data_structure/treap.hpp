#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Treap {
    using ll=long long;
    struct Node { ll v=0; uint64_t pri=0; int l=0,
        r=0, c=0, s=0; };
    vector<Node> t=vector<Node>(1);
    mt19937_64 rng;
    int rt=0;
    Treap(uint64_t
        seed=chrono::steady_clock::now().time_since_epoch().count())
        : rng(seed) {}
    void pull(int p) {
        t[p].s=t[t[p].l].s+t[t[p].r].s+t[p].c; }
    int node(ll v) { int p=t.size(); t.push_back({v,
        rng(), 0, 0, 1, 1}); return p; }
    pair<int,int> split(int p,ll v,bool eq=false) {
        if(!p) return {0,0};
        if(t[p].v<v || (eq && t[p].v==v)) {
            auto [a,b]=split(t[p].r,v,eq);
            t[p].r=a; pull(p); return {p,b};
        }
        auto [a,b]=split(t[p].l,v,eq);
        t[p].l=b; pull(p); return {a,p};
    }
    int merge(int a,int b) {
        if(!a || !b) return a?a:b;
        if(t[a].pri>t[b].pri) { t[a].r=merge(t[a].r,
            b); pull(a); return a; }
        t[b].l=merge(a,t[b].l); pull(b); return b;
    }
    void insert(ll v) {
        auto [a,b]=split(rt,v);
        auto [c,d]=split(b,v,true);
        if(c) ++t[c].c,pull(c);
        else c=node(v);
        rt=merge(merge(a,c),d);
    }
    void erase(ll v) {
        auto [a,b]=split(rt,v);
        auto [c,d]=split(b,v,true);
        if(c) {
            if(--t[c].c) pull(c);
            else c=merge(t[c].l,t[c].r);
        }
        rt=merge(merge(a,c),d);
    }
    int size() const { return t[rt].s; }
    int less(ll v) const {
        int p=rt,ans=0;
        while(p) {
            if(v<=t[p].v) p=t[p].l;
            else { ans+=t[t[p].l].s+t[p].c; p=t[p].r;
                }
        }
        return ans;
    }
    ll kth(int k) const {
        assert(1<=k && k<=size()); int p=rt;
        while(p) {
            int s=t[t[p].l].s;
            if(k<=s) p=t[p].l;
            else if(k<=s+t[p].c) return t[p].v;
            else { k-=s+t[p].c; p=t[p].r; }
        }
        abort();
    }
    optional<ll> prev(ll v) const {
        int p=rt; optional<ll> ans;
        while(p) {
            if(t[p].v<v) { ans=t[p].v; p=t[p].r; }
                else p=t[p].l;
        }
        return ans;
    }
    optional<ll> next(ll v) const {
        int p=rt; optional<ll> ans;
        while(p) {
            if(t[p].v>v) { ans=t[p].v; p=t[p].l; }
                else p=t[p].r;
        }
        return ans;
    }
};
