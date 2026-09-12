#include "../../data_structure/lazy_seg.hpp"
#include "../../data_structure/dynamic_seg.hpp"
#include "../../data_structure/persistent_seg.hpp"
#include "../../data_structure/range_kth.hpp"
#include "../../data_structure/range_distinct.hpp"
#include "../../data_structure/li_chao.hpp"
#include "../../data_structure/time_seg.hpp"
#include "../../data_structure/seg_of_seg.hpp"
#include "../../data_structure/bit.hpp"
#include "../../data_structure/ktt.hpp"
#include "../../data_structure/kd_tree.hpp"
#include "../../data_structure/bit_2d.hpp"
#include "../../data_structure/treap.hpp"
#include "../../data_structure/splay.hpp"
#include "../../data_structure/persistent_treap.hpp"
#include "../../data_structure/sparse_table.hpp"
using ll=long long;
using i128=__int128_t;
mt19937_64 rng;
int rnd(int l,int r) { return l+rng()%(r-l+1); }
pair<int,int> range(int n) { int l=rnd(0,n),r=rnd(0,n); if(l>r)swap(l,r); return {l,r}; }
template<class T> vector<T> pad(vector<T> a) { a.insert(a.begin(),T{}); return a; }
ll sum(const vector<ll>& a,int l,int r) { return accumulate(a.begin()+l,a.begin()+r,0LL); }
void linear() {
    for(int z=0;z<90;++z) {
        int n=rnd(1,70);
        vector<ll>a(n),b(n),k(n); for(auto& x:a)x=rnd(0,100);
        b=a; for(auto& x:k)x=rnd(-20,20);
        LazySeg sg(pad(a)); KTT kt(pad(k),pad(b));
        vector<i128>v(a.begin(),a.end());
        for(int q=0;q<350;++q) {
            auto [l,r]=range(n); int x=rnd(0,20),y=rnd(-20,20);
            if(rnd(0,1)) {
                if(x&1) sg.set(l+1,r,y); else sg.add(l+1,r,y); kt.upd(l+1,r,x,y);
                for(int i=l;i<r;++i) {
                    if(x&1) a[i]=y; else a[i]+=y;
                    v[i]+=i128(k[i])*x+y;
                }
            } else {
                i128 s=0; for(int i=l;i<r;++i)s+=a[i];
                assert(sg.qry(l+1,r)==s);
                if(l<r)assert(kt.qry(l+1,r)==*max_element(v.begin()+l,v.begin()+r));
            }
        }
        DynamicSeg d(-11,n-12); vector<ll>c(n);
        for(int q=0;q<350;++q) {
            auto [l,r]=range(n); ll v=rnd(-20,20);
            if(rnd(0,1)) { d.upd(l-11,r-12,v); for(int i=l;i<r;++i)c[i]+=v; }
            else { auto sz=d.t.size(); assert(d.qry(l-11,r-12)==sum(c,l,r)); assert(d.t.size()==sz); }
        }
    }
    DynamicSeg d(-1000000000000LL,999999999999LL);
    d.upd(-1000000000000LL,999999999999LL,1);
    d.upd(-1,0,4); assert(d.qry(-2,1)==12); assert(d.qry(-1000000000000LL,999999999999LL)==2000000000008LL);
    KTT k({0,-1,0,1,2},{0,0,0,-1,-2});
    k.upd(1,4,1); assert(k.qry(1,4)==0);
    k.upd(1,4,1); assert(k.qry(1,4)==2);
}
void persistent() {
    for(int z=0;z<80;++z) {
        int n=rnd(1,60); PersistentSeg p(n); vector<int>rt{0}; vector<vector<ll>>a(1,vector<ll>(n));
        for(int q=0;q<300;++q) {
            int v=rnd(0,rt.size()-1),i=rnd(0,n-1),x=rnd(-100,100);
            rt.push_back(p.upd(rt[v],i+1,x)); a.push_back(a[v]); a.back()[i]+=x;
            for(int rep=0;rep<3;++rep) {
                v=rnd(0,rt.size()-1); auto [l,r]=range(n);
                assert(p.qry(rt[v],l+1,r)==sum(a[v],l,r));
            }
        }
        vector<ll>b(n); for(auto&x:b)x=rnd(-20,20);
        RangeKth kth(pad(b)); RangeDistinct distinct(pad(b)); SparseTable st(pad(b));
        for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r) {
            vector<ll>v(b.begin()+l,b.begin()+r); sort(v.begin(),v.end());
            int k=rnd(1,r-l); assert(kth.kth(l+1,r,k)==v[k-1]);
            assert(st.qry(l+1,r)==v[0]);
            assert(distinct.qry(l+1,r)==(int)set<ll>(v.begin(),v.end()).size());
        }
    }
}
void lichao() {
    for(int z=0;z<100;++z) {
        vector<ll>xs; for(int i=0;i<rnd(1,60);++i)xs.push_back(rnd(-100,100));
        LiChao lc(pad(xs)); vector<i128>a(lc.xs.size(),LiChao::inf);
        for(int q=0;q<250;++q) {
            ll l=rnd(-110,110),r=rnd(-110,110),k=rnd(-100,100),b=rnd(-100,100);
            if(rnd(0,3)==0) { lc.add(k,b); l=LLONG_MIN; r=LLONG_MAX; }
            else lc.segment(l,r,k,b);
            for(int i=1;i<(int)a.size();++i) {
                ll x=lc.xs[i]; if(l<=x && x<=r)a[i]=min(a[i],i128(k)*x+b);
                assert(lc.qry(x)==a[i]);
            }
        }
    }
    LiChao lc({0,-1000000000000000000LL,1000000000000000000LL});
    lc.add(1000000000000000000LL,0);
    assert(lc.qry(1000000000000000000LL)==i128(1000000000000000000LL)*1000000000000000000LL);
}
void time_seg() {
    for(int z=0;z<100;++z) {
        int n=rnd(1,30),q=rnd(1,80); TimeSeg s(q); RollbackDSU d(n);
        vector<vector<pair<int,int>>>es(q);
        for(int i=0;i<100;++i) {
            auto [l,r]=range(q); int u=rnd(0,n-1),v=rnd(0,n-1); s.add(l+1,r,u+1,v+1);
            for(int j=l;j<r;++j)es[j].push_back({u,v});
        }
        s.run(d,[&](int tm,const RollbackDSU& cur) {
            vector<int>col(n); iota(col.begin(),col.end(),0);
            for(auto [a,b]:es[tm-1]) { int x=col[a],y=col[b]; for(int&c:col)if(c==x)c=y; }
            for(int a=0;a<n;++a)for(int b=0;b<n;++b)assert((col[a]==col[b])==(cur.find(a+1)==cur.find(b+1)));
            assert(cur.cc==(int)set<int>(col.begin(),col.end()).size());
        });
        assert(d.cc==n && d.snap()==0);
    }
}
void seg_of_seg() {
    for(int z=0;z<80;++z) {
        int n=rnd(1,60),m=rnd(1,50); vector<int>a(n); for(int&x:a)x=rnd(1,m);
        SegOfSeg s(pad(a),m);
        for(int q=0;q<400;++q) {
            if(rnd(0,1)) { int i=rnd(0,n-1),x=rnd(1,m); s.set(i+1,x); a[i]=x; }
            else {
                auto [l,r]=range(n); int x=rnd(-1,m+1),cnt=0;
                for(int i=l;i<r;++i)cnt+=a[i]<x;
                assert(s.less(l+1,r,x)==cnt);
                if(l<r) { vector<int>b(a.begin()+l,a.begin()+r); sort(b.begin(),b.end()); int k=rnd(1,r-l); assert(s.kth(l+1,r,k)==b[k-1]); }
            }
        }
    }
}
void bits() {
    for(int z=0;z<80;++z) {
        int n=rnd(1,80); vector<ll>a(n); BIT b(n);
        for(int q=0;q<400;++q) {
            int x=rnd(0,n-1),v=rnd(0,20); b.add(x+1,v-a[x]); a[x]=v;
            auto[l,r]=range(n); assert(b.qry(l+1,r)==sum(a,l,r));
            ll k=rnd(0,sum(a,0,n)+2),s=0; int ans=n;
            if(k<=0)ans=0; else for(int i=0;i<n;++i)if((s+=a[i])>=k){ans=i;break;}
            assert(b.lower_bound(k)==ans+1);
        }
        int m=rnd(1,30); BIT2D c(n,m); vector<vector<ll>>a2(n,vector<ll>(m));
        for(int q=0;q<200;++q) {
            int x=rnd(0,n-1),y=rnd(0,m-1),v=rnd(-20,20); c.add(x+1,y+1,v); a2[x][y]+=v;
            auto[l,r]=range(n); auto[u,w]=range(m); ll ref=0;
            for(int i=l;i<r;++i)for(int j=u;j<w;++j)ref+=a2[i][j];
            assert(c.qry(l+1,r,u+1,w)==ref);
        }
    }
    BIT b(0); assert(b.lower_bound(1)==1);
}
void kd() {
    for(int z=0;z<100;++z) {
        vector<KDTree::Point>a(rnd(0,90));
        for(int i=0;i<(int)a.size();++i)a[i]={rnd(-30,30),rnd(-30,30),rnd(-20,20),i};
        KDTree t(pad(a));
        for(int q=0;q<200;++q) {
            ll x=rnd(-40,40),y=rnd(-40,40); int ban=rnd(-1,a.size()); i128 ans=KDTree::inf;
            for(auto p:a)if(p.id!=ban)ans=min(ans,i128(x-p.x)*(x-p.x)+i128(y-p.y)*(y-p.y));
            assert(t.nearest(x,y,ban)==ans);
            ll xl=rnd(-40,40),xr=rnd(-40,40),yl=rnd(-40,40),yr=rnd(-40,40),s=0;
            for(auto p:a)if(xl<=p.x && p.x<=xr && yl<=p.y && p.y<=yr)s+=p.w;
            assert(t.qry(xl,xr,yl,yr)==s);
        }
    }
}
void treap() {
    for(int z=0;z<60;++z) {
        Treap t(rng()); multiset<ll>s;
        for(int q=0;q<1500;++q) {
            ll x=rnd(-40,40);
            if(rnd(0,1)) { t.insert(x); s.insert(x); }
            else { t.erase(x); auto it=s.find(x); if(it!=s.end())s.erase(it); }
            assert(t.size()==(int)s.size());
            assert(t.less(x)==distance(s.begin(),s.lower_bound(x)));
            auto it=s.lower_bound(x); optional<ll>pr,nx;
            if(it!=s.begin())pr=*prev(it);
            it=s.upper_bound(x); if(it!=s.end())nx=*it;
            assert(t.prev(x)==pr && t.next(x)==nx);
            if(!s.empty()) { int k=rnd(1,s.size()); assert(t.kth(k)==*next(s.begin(),k-1)); }
        }
    }
}
void splay() {
    for(int z=0;z<70;++z) {
        vector<ll>a(rnd(0,30)); for(ll&x:a)x=rnd(-20,20); Splay s(pad(a));
        for(int q=0;q<600;++q) {
            auto[l,r]=range(a.size()); int op=rnd(0,4),v=rnd(-20,20);
            if(op==0) { s.insert(l+1,v); a.insert(a.begin()+l,v); }
            if(op==1) { s.erase(l+1,r); a.erase(a.begin()+l,a.begin()+r); }
            if(op==2) { s.reverse(l+1,r); reverse(a.begin()+l,a.begin()+r); }
            if(op==3) { s.upd(l+1,r,v); for(int i=l;i<r;++i)a[i]+=v; }
            assert(s.size()==(int)a.size());
            tie(l,r)=range(a.size()); assert(s.qry(l+1,r)==sum(a,l,r));
            if(!a.empty()) { int i=rnd(0,a.size()-1); assert(s.at(i+1)==a[i]); }
        }
        for(int i=0;i<(int)a.size();++i)assert(s.at(i+1)==a[i]);
    }
}
void ptreap() {
    for(int z=0;z<60;++z) {
        vector<ll>ini(rnd(0,30)); for(ll&x:ini)x=rnd(-20,20);
        PersistentTreap t(pad(ini),rng()); vector<int>rt{t.rt}; vector<vector<ll>>vs{ini};
        for(int q=0;q<500;++q) {
            int v=rnd(0,rt.size()-1),root=rt[v]; auto a=vs[v]; auto[l,r]=range(a.size());
            int op=rnd(0,3),x=rnd(-20,20);
            if(op==0) { root=t.insert(root,l+1,x); a.insert(a.begin()+l,x); }
            if(op==1) { root=t.erase(root,l+1,r); a.erase(a.begin()+l,a.begin()+r); }
            if(op==2) { root=t.reverse(root,l+1,r); reverse(a.begin()+l,a.begin()+r); }
            if(op==3) { root=t.upd(root,l+1,r,x); for(int i=l;i<r;++i)a[i]+=x; }
            rt.push_back(root); vs.push_back(a);
            for(int rep=0;rep<5;++rep) {
                v=rep?rnd(0,rt.size()-1):int(rt.size())-1;
                assert(t.size(rt[v])==(int)vs[v].size()); tie(l,r)=range(vs[v].size());
                auto sz=t.t.size(); assert(t.qry(rt[v],l+1,r)==sum(vs[v],l,r)); assert(t.t.size()==sz);
            }
        }
        for(int v=0;v<(int)rt.size();++v)for(int i=0;i<(int)vs[v].size();++i)assert(t.qry(rt[v],i+1,i+1)==vs[v][i]);
    }
}
int main(int argc,char**argv) {
    uint64_t seed=argc>1?stoull(argv[1]):20260911; rng.seed(seed);
    linear(); persistent(); lichao(); time_seg(); seg_of_seg(); bits(); kd(); treap(); splay(); ptreap();
    cout << "PASS: all 16 templates, seed=" << seed << '\n';
}
