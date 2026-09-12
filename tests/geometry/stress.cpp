#include "../../geometry/basic.hpp"
#include "../../geometry/hull.hpp"
#include "../../geometry/triangulation.hpp"
#include "../../geometry/dynamic_hull.hpp"
#include "../../geometry/calipers.hpp"
#include "../../geometry/half_plane.hpp"
#include "../../geometry/rotating_sweep.hpp"
using namespace Geo;
mt19937_64 rng;
int ri(int a,int b) { return uniform_int_distribution<int>(a,b)(rng); }
void ck(bool ok,const char* msg) { if(!ok) { cerr<<msg<<'\n'; abort(); } }
bool near(ld a,ld b) { return fabsl(a-b)<1e-7L*(1+fabsl(a)+fabsl(b)); }
using I=__int128_t;
I ic(P a,P b,P c) {
    return I((long long)(b.x-a.x))*(long long)(c.y-a.y)-
           I((long long)(b.y-a.y))*(long long)(c.x-a.x);
}
bool bruteIn(const vector<P>& p,P q) {
    int n=p.size()-1;
    for(int i=1;i<=n;++i) if(p[i]==q) return true;
    for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j) {
        if(ic(p[i],p[j],q)==0 && dot(q-p[i],q-p[j])<=0) return true;
        for(int k=j+1;k<=n;++k) {
            if(ic(p[i],p[j],p[k])==0) continue;
            I a=ic(p[i],p[j],q),b=ic(p[j],p[k],q),c=ic(p[k],p[i],q);
            if((a>=0&&b>=0&&c>=0)||(a<=0&&b<=0&&c<=0)) return true;
        }
    }
    return false;
}
vector<P> gift(vector<P> p) {
    sort(p.begin()+1,p.end());
    p.erase(unique(p.begin()+1,p.end()),p.end());
    int n=p.size()-1;
    if(n<=1) return p;
    vector<P> h(1); int a=1;
    do {
        h.push_back(p[a]); int b=a==1?2:1;
        for(int c=1;c<=n;++c) if(c!=a) {
            I z=ic(p[a],p[b],p[c]);
            if(z<0 || (z==0 && norm2(p[c]-p[a])>norm2(p[b]-p[a]))) b=c;
        }
        a=b;
    } while(a!=1);
    return h;
}
vector<P> clip(vector<P> p,const HalfPlane::L& l) {
    vector<P> q(1); int n=p.size()-1;
    for(int i=1;i<=n;++i) {
        P a=p[i],b=p[i==n?1:i+1];
        ld x=cross(l.v,a-l.p),y=cross(l.v,b-l.p);
        bool ia=x>=-eps,ib=y>=-eps;
        if(ia) q.push_back(a);
        if(ia!=ib) q.push_back(a+(b-a)*(x/(x-y)));
    }
    return q;
}
void basic() {
    ck(segInter({0,0},{0,0},{-1,0},{1,0}),"point segment");
    ck(!segInter({0,1},{0,1},{-1,0},{1,0}),"point disjoint");
    ck(!lineInter({0,0},{1,0},{0,1},{1,1}),"parallel");
    vector<P> square={{},{0,0},{3,0},{3,3},{0,3}};
    ck(inPoly(square,{1,1})==1 && inPoly(square,{3,2})==0 &&
       inPoly(square,{4,1})==-1,"polygon");
    for(int t=0;t<10000;++t) {
        P a{ld(ri(-20,20)),ld(ri(-20,20))},b{ld(ri(-20,20)),ld(ri(-20,20))};
        P c{ld(ri(-20,20)),ld(ri(-20,20))},d{ld(ri(-20,20)),ld(ri(-20,20))};
        auto on=[](P p,P a,P b) { return ic(a,b,p)==0 && dot(p-a,p-b)<=0; };
        auto s=[](I x) { return (x>0)-(x<0); };
        bool ref=(s(ic(a,b,c))*s(ic(a,b,d))<0 && s(ic(c,d,a))*s(ic(c,d,b))<0)
            ||on(a,c,d)||on(b,c,d)||on(c,a,b)||on(d,a,b);
        ck(segInter(a,b,c,d)==ref,"segment oracle");
        if(a==b) continue;
        P x=project(c,a,b);
        ck(near(dot(c-x,b-a),0),"projection");
        auto z=lineInter(a,b,c,d);
        if(z) ck(near(cross(a,b,*z),0)&&near(cross(c,d,*z),0),"line intersection");
        ld refdist=(dot(c-a,b-a)<=0)?len(c-a):
            (dot(c-b,a-b)<=0)?len(c-b):fabsl(cross(b-a,c-a))/len(b-a);
        ck(near(segDist(c,a,b),refdist),"segment distance");
        ck(near(norm2(rot(a,0.731L)),norm2(a)),"rotation");
    }
    cout<<"basic: 10000 integer-oracle / analytic cases PASS\n";
}
void hulls() {
    for(int t=0;t<3000;++t) {
        int n=ri(0,60); vector<P> p(1);
        for(int i=1;i<=n;++i) p.push_back({ld(ri(-25,25)),ld(ri(-25,25))});
        if(t%5==0) for(int i=1;i<=n;++i) p[i].y=2*p[i].x+3;
        auto h=Hull::build(p),g=gift(p);
        ck(h==g,"hull Jarvis");
        ld d=0;
        for(int i=1;i<=n;++i) for(int j=1;j<i;++j) d=max(d,norm2(p[i]-p[j]));
        ck(near(Calipers::diameter2(h),d),"calipers brute");
        for(int j=0;j<10;++j) {
            P q{ld(ri(-30,30)),ld(ri(-30,30))};
            ck((inPoly(h,q)>=0)==bruteIn(h,q),"point in hull");
        }
    }
    for(int t=0;t<1000;++t) {
        DynamicHull h; vector<P> p(1);
        ck(!h.contains({0,0}),"empty dynamic");
        for(int i=1;i<=25;++i) {
            int x=ri(-10,10),y=ri(-10,10);
            if(t%5==0) x=0;
            if(t%5==1) y=2*x;
            h.add({x,y}); p.push_back({ld(x),ld(y)});
            auto g=gift(p);
            for(int j=0;j<12;++j) {
                int a=j==0?x:ri(-12,12),b=j==0?y:ri(-12,12);
                ck(h.contains({a,b})==bruteIn(g,{ld(a),ld(b)}),"dynamic brute");
            }
        }
    }
    DynamicHull h;
    for(long long x:{-1000000000LL,1000000000LL})
        for(long long y:{-1000000000LL,1000000000LL}) h.add({x,y});
    ck(h.contains({0,0}) && h.contains({1000000000,0}),"dynamic bound");
    cout<<"hull/calipers: 3000 cases; dynamic: 25000 insertions / 300000 queries PASS\n";
}
bool general(const vector<P>& p) {
    int n=p.size()-1;
    for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j)
        for(int k=j+1;k<=n;++k) if(ic(p[i],p[j],p[k])==0) return false;
    return true;
}
void triangles() {
    int done=0;
    while(done<1500) {
        int n=ri(3,25); vector<P> p(1);
        for(int i=1;i<=n;++i) {
            ld a=2*acosl(-1)*i/n,r=ri(100,1000);
            p.push_back({roundl(r*cosl(a)),roundl(r*sinl(a))});
        }
        if(!general(p)) continue;
        if(done%2) reverse(p.begin()+1,p.end());
        auto ts=Triangulation::build(p);
        ck(ts.size()==size_t(n-1),"triangle count");
        ld sum=0; map<pair<int,int>,int> edges;
        for(int i=1;i<(int)ts.size();++i) {
            auto [a,b,c]=ts[i];
            ld s=cross(p[a],p[b],p[c]); ck(s>0,"triangle ccw"); sum+=s;
            ck(inPoly(p,(p[a]+p[b]+p[c])/3)==1,"triangle centroid");
            for(auto [u,v]:{pair{a,b},pair{b,c},pair{c,a}}) ++edges[minmax(u,v)];
        }
        ck(near(sum,fabsl(area2(p))),"triangle area");
        for(auto [e,c]:edges) {
            auto [a,b]=e;
            ck(c==((b==a+1 || (a==1&&b==n))?1:2),"triangle edges");
            for(auto [f,d]:edges) {
                auto [u,v]=f;
                if(a==u||a==v||b==u||b==v) continue;
                ck(!segInter(p[a],p[b],p[u],p[v]),"triangle crossing");
            }
        }
        for(int j=0;j<15;++j) {
            P q{ld(ri(-1000,1000)),ld(ri(-1000,1000))};
            bool inside=false,boundary=false;
            for(int i=1;i<(int)ts.size();++i) {
                auto [a,b,c]=ts[i];
                if(onSeg(q,p[a],p[b])||onSeg(q,p[b],p[c])||onSeg(q,p[c],p[a])) boundary=true;
                if(ic(p[a],p[b],q)>0&&ic(p[b],p[c],q)>0&&ic(p[c],p[a],q)>0) inside=true;
            }
            if(!boundary) ck(inside==(inPoly(p,q)==1),"triangle coverage");
        }
        ++done;
    }
    cout<<"triangulation: 1500 CW/CCW concave polygons, area/edges/coverage PASS\n";
}
void halfplanes() {
    using L=HalfPlane::L;
    auto test=[](vector<L> a,ld B) {
        auto p=HalfPlane::solve(a,B);
        vector<P> ref={{},{-B,-B},{B,-B},{B,B},{-B,B}};
        for(int i=1;i<(int)a.size();++i) ref=clip(ref,a[i]);
        ck(near(fabsl(area2(p)),fabsl(area2(ref))),"HPI clipping area");
        for(int i=1;i<(int)p.size();++i) {
            ck(fabsl(p[i].x)<=B+1e-7L&&fabsl(p[i].y)<=B+1e-7L,"HPI box");
            for(int j=1;j<(int)a.size();++j)
                ck(cross(a[j].v,p[i]-a[j].p)>=-1e-7L,"HPI feasible");
        }
    };
    for(int t=0;t<10000;++t) {
        vector<L> a={L({0,0},{1,0})}; int n=ri(0,35);
        for(int i=1;i<=n;++i) {
            P p{ld(ri(-12,12)),ld(ri(-12,12))},v;
            do { v={ld(ri(-5,5)),ld(ri(-5,5))}; } while(v==P{});
            if(t%3==0) v={ld(i%2),ld(1-i%2)};
            if(t%3==1) p=v*ld(ri(-5,5));
            a.emplace_back(p,p+v);
            if(i%7==0) a.push_back(a.back());
        }
        test(a,10);
    }
    test({L({0,0},{1,0}),L({0,0},{1,0}),L({0,0},{-1,0})},10);
    test({L({0,0},{1,0}),L({0,1},{1,1}),L({0,0},{-1,0})},10);
    test({L({0,0},{1,0}),L({0,0},{1,0}),L({0,0},{0,-1}),L({0,0},{-1,1})},10);
    cout<<"half-plane: 10000 clipping-oracle cases + empty/point/segment PASS\n";
}
void sweeps() {
    for(int t=0;t<1500;++t) {
        int n=ri(1,20); vector<P> q(1);
        while((int)q.size()<=n) {
            P p{ld(ri(-40,40)),ld(ri(-40,40))};
            bool ok=true;
            for(int i=1;i<(int)q.size();++i) {
                if(p==q[i]) ok=false;
                for(int j=1;j<i;++j) if(ic(q[i],q[j],p)==0) ok=false;
            }
            if(ok) q.push_back(p);
        }
        if(t==0) q={{},{0,0},{2,0},{2,2},{0,2}},n=4;
        vector<RotatingSweep::P> p(n+1);
        for(int i=1;i<=n;++i) p[i]={(long long)q[i].x,(long long)q[i].y};
        RotatingSweep s(p); auto init=s.ord; int events=0;
        s.run([&](int l,int r) {
            events+=r-l+1; auto e=s.ev[l];
            vector<int> ref(n+1); iota(ref.begin()+1,ref.end(),1);
            sort(ref.begin()+1,ref.end(),[&](int a,int b) {
                I x=I(e.x)*p[a].y-I(e.y)*p[a].x,y=I(e.x)*p[b].y-I(e.y)*p[b].x;
                if(x!=y) return x<y;
                return I(e.x)*p[a].x+I(e.y)*p[a].y>I(e.x)*p[b].x+I(e.y)*p[b].y;
            });
            ck(ref==s.ord,"rotation projection oracle");
            for(int i=1;i<=n;++i) ck(s.pos[s.ord[i]]==i,"rotation inverse");
        });
        reverse(init.begin()+1,init.end());
        ck(s.ord==init && events==n*(n-1)/2,"rotation final");
    }
    cout<<"rotating sweep: 1500 exact projection-sort oracle cases PASS\n";
}
int main(int argc,char** argv) {
    uint64_t seed=argc>1?stoull(argv[1]):20260912;
    rng.seed(seed); cout<<"seed="<<seed<<endl;
    basic(); hulls(); triangles(); halfplanes(); sweeps();
    cout<<"ALL PASS\n";
}
