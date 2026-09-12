#include "../../math/pollard_rho.hpp"
#include "../../math/crt.hpp"
int main() {
    char op; PollardRho rho(20260912);
    while(cin>>op) {
        if(op=='P') { uint64_t n;cin>>n;cout<<MillerRabin::prime(n)<<'\n'; }
        if(op=='F') {
            uint64_t n;cin>>n;auto f=rho.factor(n);
            cout<<f.size()-1;for(size_t i=1;i<f.size();++i)cout<<' '<<f[i];cout<<'\n';
        }
        if(op=='C') {
            int n;cin>>n;CRT s;
            while(n--) {
                long long a,b;cin>>a>>b;
                cout<<int(s.add(a,b))<<' '<<s.r<<' '<<s.m<<' ';
            }
            cout<<'\n';
        }
    }
}
