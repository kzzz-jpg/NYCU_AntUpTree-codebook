#pragma once
#include <bits/stdc++.h>
using namespace std;

struct PersistentTreap {
    using ll=long long;
    struct Node { int l=0, r=0, sz=0; ll v=0, s=0,
        tag=0; uint64_t pri=0; bool rev=false; };
    vector<Node> t=vector<Node>(1);
    mt19937_64 rng;
    int rt=0;
    PersistentTreap(const vector<ll>& a=vector<ll>(1),
        uint64_t
        seed=chrono::steady_clock::now().time_since_epoch().count())
        : rng(seed) {
        vector<int> st;
        assert(!a.empty());
        for(int i=1;i<(int)a.size();++i) {
            ll v=a[i];
            int p=node(v),last=0;
            while(!st.empty()  &&
                t[st.back()].pri<t[p].pri) {
                last=st.back(); st.pop_back(); }
            t[p].l=last;
            if(!st.empty()) t[st.back()].r=p;
            st.push_back(p);
        }
        if(!st.empty()) { rt=st[0]; build(rt); }
    }
    int node(ll v) {
        int p=t.size(); t.push_back({0, 0, 1, v, v, 0,
            rng(), false}); return p;
    }
    int clone(int p) { if(!p) return 0; int
        q=t.size(); t.push_back(t[p]); return q; }
    void pull(int p) {
        t[p].sz=t[t[p].l].sz+t[t[p].r].sz+1;
        t[p].s=t[t[p].l].s+t[t[p].r].s+t[p].v;
    }
    void build(int p) { if(p) { build(t[p].l);
        build(t[p].r); pull(p); } }
    void add(int p, ll v) { if(p) { t[p].v+=v;
        t[p].s+=v*t[p].sz; t[p].tag+=v; } }
    void flip(int p) { if(p) { swap(t[p].l, t[p].r);
        t[p].rev^=1; } }
    void push(int p) {
        if(!t[p].rev && !t[p].tag) return;
        int a=clone(t[p].l),b=clone(t[p].r);
        t[p].l=a; t[p].r=b;
        for(int q : {a, b}) { if(t[p].rev) flip(q);
            add(q, t[p].tag); }
        t[p].rev=false; t[p].tag=0;
    }
    pair<int,int> split(int p,int k) {
        if(!p) return {0,0};
        p=clone(p); push(p); int s=t[t[p].l].sz;
        if(k<=s) {
            auto [a, b]=split(t[p].l, k); t[p].l=b;
                pull(p); return {a, p};
        }
        auto [a, b]=split(t[p].r, k-s-1); t[p].r=a;
            pull(p); return {p, b};
    }
    int merge(int a,int b) {
        if(!a || !b) return a?a:b;
        if(t[a].pri>t[b].pri) {
            a=clone(a); push(a); int q=merge(t[a].r,
                b); t[a].r=q; pull(a); return a;
        }
        b=clone(b); push(b); int q=merge(a, t[b].l);
            t[b].l=q; pull(b); return b;
    }
    int insert(int root,int i,ll v) {
        auto [a, b]=split(root, i-1); int p=node(v);
            return merge(merge(a, p), b);
    }
    int erase(int root,int l,int r) {
        auto [a, c]=split(root, r); auto [b,
            d]=split(a, l-1); (void)d; return merge(b,
            c);
    }
    int upd(int root,int l,int r,ll v) {
        auto [a, c]=split(root, r); auto [b,
            d]=split(a, l-1);
        d=clone(d); add(d, v); return merge(merge(b,
            d), c);
    }
    int reverse(int root,int l,int r) {
        auto [a, c]=split(root, r); auto [b,
            d]=split(a, l-1);
        d=clone(d); flip(d); return merge(merge(b, d),
            c);
    }
    ll qry(int p, int l, int r, ll tag=0, bool
        rev=false) const {
        if(!p || l>r) return 0;
        if(l==1  &&  r==t[p].sz) return
            t[p].s+tag*t[p].sz;
        int a=rev ? t[p].r : t[p].l, b=rev ? t[p].l :
            t[p].r, s=t[a].sz;
        ll ans=0;
        if(l<=s) ans+=qry(a, l, min(r, s),
            tag+t[p].tag, rev^t[p].rev);
        if(l<=s+1 && s+1<=r) ans+=t[p].v+tag;
        if(r>s+1) ans+=qry(b, max(1, l-s-1), r-s-1,
            tag+t[p].tag, rev^t[p].rev);
        return ans;
    }
    int size(int root) const { return t[root].sz; }
};
