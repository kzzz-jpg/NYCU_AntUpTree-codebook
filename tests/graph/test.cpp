#include "../../graph/02_sat.hpp"
#include "../../graph/03_ebcc.hpp"
#include "../../graph/04_vbcc.hpp"
#include "../../graph/04_block_cut_tree.hpp"
#include "../../graph/05_hungarian.hpp"
#include "../../graph/07_mcmf.hpp"
#include "../../graph/08_gomory_hu.hpp"
#include "../../graph/09_hld.hpp"
#include "../../graph/10_lca.hpp"
#include "../../graph/11_centroid.hpp"
#include "../../graph/12_long_chain.hpp"
#include "../../graph/13_lct.hpp"
#include "../../graph/14_ett.hpp"
mt19937 gen(817236);
int rnd(int a,int b) { return a+gen()%(b-a+1); }
using Mat=vector<vector<int>>;
vector<int> path(Mat &g,int s,int t) {
    int n=g.size()-1;
    vector<int> p(n+1,-1); queue<int> q;
    p[s]=0; q.push(s);
    while (!q.empty()) {
        int u=q.front(); q.pop();
        for (int v=1;v<=n;++v) if (g[u][v] && p[v]<0)
            p[v]=u,q.push(v);
    }
    vector<int> a;
    if (p[t]<0) return a;
    for (int u=t;u;u=p[u]) a.push_back(u);
    reverse(a.begin(),a.end()); return a;
}
void dynamic() {
    for (int it=0;it<100;++it) {
        int n=25; Mat g(n+1,vector<int>(n+1));
        LCT l(n); ETT e(n); vector<ll>a(n+1),b(n+1);
        for (int z=0;z<2000;++z) {
            int u=rnd(1,n),v=rnd(1,n),op=rnd(0,6);
            auto p=path(g,u,v); bool con=!p.empty();
            assert(l.connected(u,v)==con);
            assert(e.connected(u,v)==con);
            if (op==0) {
                assert(l.link(u,v)==!con); assert(e.link(u,v)==!con);
                if (!con) g[u][v]=g[v][u]=1;
            } else if (op==1) {
                bool has=g[u][v];
                assert(l.cut(u,v)==has); assert(e.cut(u,v)==has);
                if (has) g[u][v]=g[v][u]=0;
            } else if (op==2) {
                ll d=rnd(-50,50); a[u]=b[u]=d;l.set(u,d);e.set(u,d);
            } else if (op==3 && con) {
                ll d=rnd(-10,10); l.add(u,v,d);
                for (int x:p) a[x]+=d;
            } else if (op==4) {
                ll d=rnd(-10,10);e.add(u,d);
                for (int x=1;x<=n;++x) if (!path(g,u,x).empty()) b[x]+=d;
            } else if (op==5 && con) {
                auto q=l.query(u,v);ll s=0,mn=LLONG_MAX,mx=LLONG_MIN;
                for (int x:p) s+=a[x],mn=min(mn,a[x]),mx=max(mx,a[x]);
                assert(q.sum==s && q.mn==mn && q.mx==mx && q.sz==(int)p.size());
            } else {
                ll s=0;int c=0;
                for (int x=1;x<=n;++x) if (!path(g,u,x).empty()) s+=b[x],++c;
                assert(e.sum(u)==s && e.size(u)==c);
            }
        }
        assert((int)e.t.size()<=3*n+1);
    }
    cout<<"dynamic: 200000 operations passed\n";
}
void trees() {
    for (int it=0;it<300;++it) {
        int n=rnd(1,60);HLD h(n);LCA l(n);Centroid c(n);LongChain q(n);
        Mat g(n+1,vector<int>(n+1));
        vector<int> p(n+1),dep(n+1),mark(n+1); vector<ll> w(n+1);
        dep[1]=1;
        for (int u=1;u<=n;++u) l.w[u]=rnd(-30,30);
        for (int u=2;u<=n;++u) {
            p[u]=rnd(1,u-1);dep[u]=dep[p[u]]+1;w[u]=rnd(-30,30);
            g[u][p[u]]=g[p[u]][u]=1;
            h.add(u,p[u]);l.add(u,p[u],w[u]);c.add(u,p[u]);q.add(u,p[u]);
        }
        h.build();l.build();c.build();q.build();
        for (int u=1;u<=n;++u) {
            vector<int>cnt(n+1);int best=0;
            for (int v=1;v<=n;++v) {
                int x=v;while (dep[x]>dep[u]) x=p[x];
                if (x==u) ++cnt[dep[v]-dep[u]];
            }
            for (int d=0;d<=n;++d) if (cnt[d]>cnt[best]) best=d;
            assert(q.ans[u]==best);
            for (int k=0;k<=dep[u];++k) {
                int x=u;for (int z=0;z<k;++z)x=p[x];
                assert(h.jump(u,k)==x && l.jump(u,k)==x);
            }
        }
        for (int z=0;z<150;++z) {
            int u=rnd(1,n),v=rnd(1,n);auto a=path(g,u,v);
            int rt=*min_element(a.begin(),a.end(),[&](int x,int y){return dep[x]<dep[y];});
            assert(h.lca(u,v)==rt && l.lca(u,v)==rt);
            for (int edge=0;edge<2;++edge) {
                ll mn=LLONG_MAX,mx=LLONG_MIN;vector<int> want,got;
                for (int x:a) if (!edge || x!=rt) {
                    ll val=edge?w[x]:l.w[x];mn=min(mn,val);mx=max(mx,val);want.push_back(x);
                }
                auto r=l.query(u,v,edge);assert(r.mn==mn && r.mx==mx);
                h.path(u,v,[&](int a,int b){for(int i=a;i<=b;++i)got.push_back(h.rev[i]);},edge);
                sort(want.begin(),want.end());sort(got.begin(),got.end());assert(want==got);
            }
            if (rnd(0,2)==0) mark[u]=1,c.mark(u);
            int want=Centroid::INF;
            for (int x=1;x<=n;++x) if (mark[x]) want=min(want,(int)path(g,u,x).size()-1);
            assert(c.query(u)==(want==Centroid::INF?-1:want));
        }
    }
    cout<<"trees: 300 trees passed\n";
}
int comps(int n,vector<pair<int,int>>&es,int skip=-1,int ban=0) {
    Mat g(n+1,vector<int>(n+1));
    for(int k=0;k<(int)es.size();++k) if(k!=skip) {
        auto[u,v]=es[k];if(u!=ban && v!=ban)g[u][v]=g[v][u]=1;
    }
    vector<int> vis(n+1);int cnt=0;
    for(int u=1;u<=n;++u)if(u!=ban && !vis[u]) {
        ++cnt;for(int v=1;v<=n;++v)if(v!=ban && !path(g,u,v).empty())vis[v]=1;
    }
    return cnt;
}
void connectivity() {
    for(int it=0;it<1000;++it) {
        int n=rnd(1,8);SCC s(n);Mat a(n+1,vector<int>(n+1));
        for(int u=1;u<=n;++u) for(int v=1;v<=n;++v) if(rnd(0,3)==0)s.add(u,v),a[u][v]=1;
        for(int u=1;u<=n;++u)a[u][u]=1;
        for(int k=1;k<=n;++k)for(int u=1;u<=n;++u)for(int v=1;v<=n;++v)a[u][v]|=a[u][k]&a[k][v];
        s.build();for(int u=1;u<=n;++u)for(int v=1;v<=n;++v)assert((s.id[u]==s.id[v])==(a[u][v]&&a[v][u]));
        for(int u=1;u<=s.cnt;++u)for(int v:s.dag[u])assert(u>v);
        SAT t(n);vector<array<int,4>>cla;
        for(int z=0;z<20;++z){int u=rnd(1,n),v=rnd(1,n),a=rnd(0,1),b=rnd(0,1);cla.push_back({u,a,v,b});t.either(u,a,v,b);}
        bool ok=false;
        for(int mask=0;mask<(1<<n);++mask){bool yes=true;for(auto[u,a,v,b]:cla)yes&=(((mask>>(u-1))&1)==a||((mask>>(v-1))&1)==b);ok|=yes;}
        assert(t.solve()==ok);if(ok)for(auto[u,a,v,b]:cla)assert(t.ans[u]==a||t.ans[v]==b);
        EBCC e(n);VBCC b(n);vector<pair<int,int>>es;
        for(int z=0;z<15;++z){int u=rnd(1,n),v=rnd(1,n);es.push_back({u,v});e.add(u,v);b.add(u,v);}
        e.build();b.build();int base=comps(n,es);
        for(int k=0;k<(int)es.size();++k)assert(e.br[k+1]==(comps(n,es,k)>base));
        for(int u=1;u<=n;++u)assert(b.cut[u]==(comps(n,es,-1,u)>base));
        vector<pair<int,int>> no;for(int k=0;k<(int)es.size();++k)if(!e.br[k+1])no.push_back(es[k]);
        Mat gg(n+1,vector<int>(n+1));for(auto[u,v]:no)gg[u][v]=gg[v][u]=1;
        for(int u=1;u<=n;++u)for(int v=1;v<=n;++v)assert((e.id[u]==e.id[v])==!path(gg,u,v).empty());
        // 窮舉簡單環：同一環上的邊屬同一 vBCC。
        vector<pair<int,int>> se;Mat sg(n+1,vector<int>(n+1));
        for(auto[u,v]:es)if(u!=v)sg[u][v]=sg[v][u]=1;
        for(int u=1;u<=n;++u)for(int v=u+1;v<=n;++v)if(sg[u][v])se.push_back({u,v});
        int m=se.size();vector<int>d(m);iota(d.begin(),d.end(),0);
        function<int(int)>find=[&](int x){return d[x]==x?x:d[x]=find(d[x]);};
        Mat id(n+1,vector<int>(n+1,-1));for(int k=0;k<m;++k){auto[u,v]=se[k];id[u][v]=id[v][u]=k;}
        for(int st=1;st<=n;++st){vector<int>vs{st},ed;function<void(int,int)>dfs=[&](int u,int mask){
            for(int v=st;v<=n;++v)if(sg[u][v]){
                if(v==st && vs.size()>=3){int r=find(id[u][v]);for(int k:ed)d[find(k)]=r;}
                else if(!(mask>>(v-1)&1)){vs.push_back(v);ed.push_back(id[u][v]);dfs(v,mask|(1<<(v-1)));vs.pop_back();ed.pop_back();}
            }
        };dfs(st,1<<(st-1));}
        set<vector<int>> want,got;map<int,set<int>>groups;
        for(int k=0;k<m;++k){auto[u,v]=se[k];groups[find(k)].insert(u);groups[find(k)].insert(v);}
        for(auto &[k,vs]:groups)want.insert(vector<int>(vs.begin(),vs.end()));
        for(int u=1;u<=n;++u){bool iso=true;for(int v=1;v<=n;++v)iso&=!sg[u][v];if(iso)want.insert({u});}
        for(int k=1;k<(int)b.blk.size();++k){auto vs=b.blk[k];sort(vs.begin(),vs.end());got.insert(vs);}
        assert(want==got);
        BlockCutTree bt(n,b.blk);
        int nodes=bt.tr.size()-1,edges=0;for(auto&v:bt.tr)edges+=v.size();assert(edges/2==nodes-base);
    }
    cout<<"connectivity: 1000 graphs and SAT instances passed\n";
}
ll mincut(int n,vector<tuple<int,int,ll>>&e,int s,int t,bool und) {
    ll ans=LLONG_MAX;
    for(int mask=0;mask<(1<<n);++mask)if((mask>>(s-1)&1)&&!(mask>>(t-1)&1)){
        ll c=0;for(auto[u,v,w]:e){bool a=mask>>(u-1)&1,b=mask>>(v-1)&1;if(und?a!=b:a&&!b)c+=w;}ans=min(ans,c);
    }return ans;
}
void flows() {
    for(int it=0;it<400;++it){int n=rnd(2,7);Dinic d(n);GomoryHu h(n);vector<tuple<int,int,ll>>e;
        for(int z=0;z<15;++z){int u=rnd(1,n),v=rnd(1,n);ll c=rnd(0,9);e.push_back({u,v,c});d.add(u,v,c);h.add(u,v,c);}
        ll f=d.flow(1,n);assert(f==mincut(n,e,1,n,false));auto side=d.side(1);ll cut=0;for(auto[u,v,c]:e)if(side[u]&&!side[v])cut+=c;assert(cut==f);
        h.build();
        for(int s=1;s<=n;++s){vector<ll>a(n+1);function<void(int,int,ll)>dfs=[&](int u,int p,ll z){a[u]=z;for(auto[v,c]:h.tr[u])if(v!=p)dfs(v,u,min(z,c));};dfs(s,0,LLONG_MAX);for(int t=s+1;t<=n;++t)assert(a[t]==mincut(n,e,s,t,true));}
        int a=rnd(1,5),b=rnd(1,6);Hungarian k(a,b);MCMF mf(a+b+2);int s=a+b+1,t=s+1;
        for(int u=1;u<=a;++u)mf.add(s,u,1,0);
        for(int v=1;v<=b;++v)mf.add(a+v,t,1,0);
        for(int u=1;u<=a;++u)for(int v=1;v<=b;++v)if(rnd(0,4)) {ll w=rnd(-20,20);k.add(u,v,w);mf.add(u,a+v,1,-w);}
        ll best=LLONG_MIN,flowcost=LLONG_MIN,any=0;int maxf=-1;
        function<void(int,int,int,ll)>dfs=[&](int u,int mask,int f,ll val){if(u>a){any=max(any,val);if(f==a)best=max(best,val);if(f>maxf)maxf=f,flowcost=val;else if(f==maxf)flowcost=max(flowcost,val);return;}dfs(u+1,mask,f,val);for(int v=1;v<=b;++v)if(!(mask>>(v-1)&1)&&k.w[u][v]!=-k.INF)dfs(u+1,mask|(1<<(v-1)),f+1,val+k.w[u][v]);};
        dfs(1,0,0,0);auto res=k.solve();assert(res.has_value()==(best!=LLONG_MIN));if(res)assert(*res==best);assert(k.any()==any);
        auto [ff,cc]=mf.flow(s,t);assert(ff==maxf && cc==-flowcost);
    }
    for(int it=0;it<200;++it) {
        int n=4,m=6;MCMF f(n);vector<array<int,4>>es;
        vector<int>pot(n+1),bal(n+1);
        for(int u=1;u<=n;++u)pot[u]=rnd(-5,5);
        for(int k=0;k<m;++k){int u=rnd(1,n),v=rnd(1,n);while(v==u)v=rnd(1,n);int c=rnd(0,2),w=rnd(0,5)+pot[v]-pot[u];es.push_back({u,v,c,w});f.add(u,v,c,w);}
        ll bf=-1,bc=LLONG_MAX;
        function<void(int,ll)>dfs=[&](int k,ll cost){
            if(k==m){if(bal[2]||bal[3]||bal[1]<0||bal[n]!=-bal[1])return;
                if(bal[1]>bf)bf=bal[1],bc=cost;else if(bal[1]==bf)bc=min(bc,cost);return;}
            auto[u,v,c,w]=es[k];
            for(int z=0;z<=c;++z){bal[u]+=z;bal[v]-=z;dfs(k+1,cost+z*w);bal[u]-=z;bal[v]+=z;}
        };dfs(0,0);auto [ff,cc]=f.flow(1,n);assert(ff==bf && cc==bc);
    }
    cout<<"MCMF: 200 capacitated cyclic graphs passed\n";
    MCMF bad(2);bad.add(1,2,1,-1);bad.add(2,1,1,0);bool threw=false;try{bad.flow(1,2);}catch(runtime_error&){threw=true;}assert(threw);
    cout<<"flows: 400 min-cut, matching and MCMF instances passed\n";
}
int main(){connectivity();flows();trees();dynamic();cout<<"ALL PASSED\n";}
