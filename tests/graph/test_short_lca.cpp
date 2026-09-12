#include "../../graph/09_hld_lca.hpp"
int main() {
    mt19937 rng(20260912);
    for(int n=1;n<=200;++n) {
        HLDLCA h(n);
        for(int v=2;v<=n;++v) h.add(v,1+rng()%(v-1));
        for(int r:{1,n}) {
            h.build(r);
            for(int u=1;u<=n;++u) for(int v=1;v<=n;++v) {
                int a=u,b=v;
                while(a!=b) {
                    if(h.dep[a]<h.dep[b]) swap(a,b);
                    a=h.p[a];
                }
                assert(h.lca(u,v)==a);
            }
        }
    }
    cout<<"Short LCA random trees / all pairs / reroot: PASS\n";
}
