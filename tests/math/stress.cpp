#include "../../math/pollard_rho.hpp"
#include "../../math/matrix.hpp"
#include "../../math/crt.hpp"
#include "../../math/gauss.hpp"
#include "../../math/ntt.hpp"
#include "../../math/fft.hpp"
#include "../../math/quotient_blocks.hpp"
using ll=long long;
using u64=uint64_t;
using I=__int128_t;
// Exact fractions for small integer rank oracles.
struct Fraction {
    I p=0,q=1;
    Fraction(I a=0,I b=1):p(a),q(b) {
        if(q<0)p=-p,q=-q;
        I x=p<0?-p:p,y=q;
        while(y) { I r=x%y;x=y;y=r; }
        p/=x;q/=x;
    }
    bool operator==(int x) const { return p==I(x)*q; }
    Fraction operator/(Fraction b) const { return {p*b.q,q*b.p}; }
    Fraction operator*(Fraction b) const { return {p*b.p,q*b.q}; }
    void operator-=(Fraction b) { *this=Fraction(p*b.q-b.p*q,q*b.q); }
};
mt19937_64 rng;
int rnd(int l,int r) { return l+rng()%(r-l+1); }
template<class T> vector<T> pad(vector<T> a) {
    a.insert(a.begin(),T(777)); return a;
}
template<class T> vector<T> unpad(vector<T> a) {
    assert(!a.empty() && a[0]==0);
    a.erase(a.begin()); return a;
}
void primes() {
    const int N=1000000;
    vector<bool> sieve(N+1,true); sieve[0]=sieve[1]=false;
    for(int p=2;p*p<=N;++p) if(sieve[p])
        for(int j=p*p;j<=N;j+=p) sieve[j]=false;
    for(int i=0;i<=N;++i) assert(MillerRabin::prime(i)==sieve[i]);
    for(int z=0;z<2000;++z) {
        u64 n=rng()%10000000000ULL; bool p=n>=2;
        for(u64 d=2;d*d<=n && p;++d) if(n%d==0) p=false;
        assert(MillerRabin::prime(n)==p);
    }
    for(u64 n:{341ULL,561ULL,3215031751ULL,341550071728321ULL,
        3825123056546413051ULL,18446744073709551615ULL})
        assert(!MillerRabin::prime(n));
    assert(MillerRabin::prime(18446744073709551557ULL));
    PollardRho rho(rng());
    for(int z=0;z<1500;++z) {
        u64 n=1+rng()%1000000000ULL, x=n;
        vector<u64> want;
        for(u64 p=2;p*p<=x;++p)
            while(x%p==0) want.push_back(p),x/=p;
        if(x>1) want.push_back(x);
        assert(unpad(rho.factor(n))==want);
    }
    vector<pair<u64,vector<u64>>> hard={
        {1,{}},{1ULL<<63,vector<u64>(63,2)},
        {18446744073709551615ULL,{3,5,17,257,641,65537,6700417}},
        {18446744073709551557ULL,{18446744073709551557ULL}},
        {4294967291ULL*4294967279ULL,{4294967279ULL,4294967291ULL}},
        {4294967291ULL*4294967291ULL,{4294967291ULL,4294967291ULL}}};
    for(auto [n,w]:hard) assert(unpad(rho.factor(n))==w);
    cout<<"MillerRabin: sieve 0..1000000, 2000 trial-division cases, pseudoprimes and uint64 edges PASS\n";
    cout<<"PollardRho: 1500 trial-division cases and hard 64-bit factorizations PASS\n";
}
void euclid() {
    vector<ll> edge={LLONG_MIN,LLONG_MAX,-1,0,1,2,-2};
    for(int z=0;z<10000;++z) {
        ll a=z<49?edge[z/7]:(ll)rng(), b=z<49?edge[z%7]:(ll)rng();
        auto [g,x,y]=Exgcd::solve(a,b);
        I aa=a,bb=b; if(aa<0)aa=-aa;if(bb<0)bb=-bb;
        while(bb) { I r=aa%bb;aa=bb;bb=r; }
        assert(g==aa && I(a)*x+I(b)*y==g);
    }
    for(ll m=1;m<=100;++m) for(ll a=-100;a<=100;++a) {
        auto inv=Exgcd::inverse(a,m); ll want=-1;
        for(ll x=0;x<m;++x) if((a*x%m+m)%m==1%m) {want=x;break;}
        assert(bool(inv)==(want>=0)); if(inv)assert(*inv==want);
    }
    for(int z=0;z<3000;++z) {
        CRT s; vector<pair<ll,ll>> eq;
        for(int j=0;j<4;++j) {
            ll a=rnd(-30,30),b=rnd(1,12), oldr=s.r,oldm=s.m;
            ll L=lcm(oldm,b),want=-1;
            for(ll x=oldr;x<L;x+=oldm)
                if(x%b==(a%b+b)%b) {want=x;break;}
            auto st=s.add(a,b);
            if(want<0) {assert(st==CRT::NO_SOLUTION);assert(s.r==oldr && s.m==oldm);break;}
            assert(st==CRT::OK && s.r==want && s.m==L);
        }
    }
    CRT c; assert(c.add(LLONG_MIN,LLONG_MAX)==CRT::OK);
    assert(c.r==LLONG_MAX-1);
    auto r=c.r,m=c.m; assert(c.add(0,2)==CRT::OVERFLOW);
    assert(c.r==r && c.m==m);
    assert(c.add(0,LLONG_MAX)==CRT::NO_SOLUTION);
    assert(c.r==r && c.m==m);
    cout<<"Exgcd: 10000 Bezout/gcd cases, exhaustive small inverses PASS\nCRT: 3000 brute-force systems, negative residues, overflow and unchanged failure state PASS\n";
}
void matrices() {
    for(int z=0;z<1000;++z) {
        int n=rnd(1,5),e=rnd(0,16);ll mod=z%3==0?LLONG_MAX:rnd(1,10000);
        Matrix a(n,mod);for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)a.a[i][j]=rng()%mod;
        vector<vector<I>> b(n,vector<I>(n));
        for(int i=0;i<n;++i)b[i][i]=1%mod;
        for(int t=0;t<e;++t) {
            auto c=b;for(auto& row:c)for(auto& x:row)x=0;
            for(int i=0;i<n;++i)for(int j=0;j<n;++j)for(int k=0;k<n;++k)
                c[i][j]=(c[i][j]+b[i][k]*a.a[k+1][j+1])%mod;
            for(auto& row:c)for(auto& x:row)x%=mod;
            b=c;
        }
        auto got=a.power(e);
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)assert(got.a[i+1][j+1]==b[i][j]);
    }
    Matrix s(1,1000000007); s.a[1][1]=2;
    assert((u64)s.power(UINT64_MAX).a[1][1]==MillerRabin::power(2,UINT64_MAX,s.mod));
    cout<<"Matrix: 1000 repeated-multiplication oracles, mod 1/LLONG_MAX, uint64 exponent PASS\n";
}
int exact_rank(vector<vector<Fraction>> a,int cols) {
    int row=0,n=a.size();
    for(int c=0;c<cols && row<n;++c) {
        int p=row;while(p<n && a[p][c]==0)++p;
        if(p==n)continue;
        swap(a[p],a[row]);
        for(int i=row+1;i<n;++i) {
            auto f=a[i][c]/a[row][c];
            for(int j=c;j<cols;++j)a[i][j]-=f*a[row][j];
        }
        ++row;
    }
    return row;
}
void gaussian() {
    for(int z=0;z<4000;++z) {
        int n=rnd(0,5),m=rnd(0,5);
        vector<vector<double>> a(n+1,vector<double>(m+2));
        vector<vector<Fraction>> q(n,vector<Fraction>(m+1));
        for(int i=0;i<n;++i)for(int j=0;j<=m;++j)q[i][j]=ll(a[i+1][j+1]=rnd(-3,3));
        int rank=exact_rank(q,m), aug=exact_rank(q,m+1);
        auto ans=Gauss::solve(a,m);
        assert(ans.rank==rank && ans.status==(rank<aug?-1:rank==m?0:1));
        if(ans.status!=-1)for(int i=1;i<=n;++i) {
            double v=0;for(int j=1;j<=m;++j)v+=a[i][j]*ans.x[j];
            assert(abs(v-a[i][m+1])<1e-7);
        }
    }
    cout<<"Gauss: 4000 exact-rational rank/status comparisons and residual checks, rectangular/empty systems PASS\n";
}
void convolution() {
    for(int z=0;z<2000;++z) {
        int n=rnd(0,90),m=rnd(0,90);
        vector<ll>a(n),b(m);vector<int>aa(n),bb(m);
        for(int i=0;i<n;++i)aa[i]=a[i]=rnd(-10000,10000);
        for(int i=0;i<m;++i)bb[i]=b[i]=rnd(-10000,10000);
        if(z%2) {for(int&x:aa)x=(int)rng();for(int&x:bb)x=(int)rng();}
        vector<ll> want(n && m?n+m-1:0);vector<I>wmod(want.size());
        for(int i=0;i<n;++i)for(int j=0;j<m;++j) {
            want[i+j]+=a[i]*b[j]; wmod[i+j]+=I(aa[i])*bb[j];
        }
        assert(unpad(FFT::multiply(pad(a),pad(b)))==want);
        auto got=unpad(NTT::multiply(pad(aa),pad(bb)));
        assert(got.size()==wmod.size());
        for(int i=0;i<(int)got.size();++i)assert(got[i]==Exgcd::norm(wmod[i],NTT::mod));
    }
    vector<int>a(1<<17,1);auto b=unpad(NTT::multiply(pad(a),pad(a)));
    vector<ll>c(1<<17,100);auto d=unpad(FFT::multiply(pad(c),pad(c)));
    for(int i=0;i<(int)b.size();++i) {
        ll want=min(i+1,(int)b.size()-i);assert(b[i]==want);assert(d[i]==want*10000);
    }
    for(int k=0;k<=18;++k) {
        vector<int>x(1<<k);for(int&v:x)v=rng()%NTT::mod;auto y=x;
        NTT::transform(y,false);NTT::transform(y,true);assert(x==y);
        vector<FFT::C>f(1<<k);for(auto&v:f)v={double(rnd(-10,10)),double(rnd(-10,10))};auto g=f;
        FFT::transform(g,false);FFT::transform(g,true);
        for(int i=0;i<(int)f.size();++i)assert(abs(f[i]-g[i])<1e-7);
    }
    cout<<"NTT/FFT: 2000 quadratic convolution oracles each, length-131072 inputs, transform round-trips to 2^18 PASS\n";
}
void blocks() {
    for(ll n=0;n<=2000;++n) {
        ll next=1; I sum=0,want=0;
        QuotientBlocks::run(n,[&](ll l,ll r,ll q){
            assert(l==next && r>=l && r<=n && n/l==q && n/r==q);
            if(r<n)assert(n/(r+1)!=q);
            for(ll i=l;i<=r;++i)assert(n/i==q);
            next=r+1;sum+=I(r-l+1)*q;
        });
        for(ll i=1;i<=n;++i)want+=n/i;
        assert(next==n+1 && sum==want);
    }
    for(int z=0;z<3000;++z) {
        ll n=rnd(0,500),m=rnd(0,500),next=1;I sum=0,want=0;
        QuotientBlocks::run(n,m,[&](ll l,ll r,ll a,ll b){
            assert(l==next && r>=l && r<=min(n,m));
            for(ll i=l;i<=r;++i)assert(n/i==a && m/i==b);
            if(r<min(n,m))assert(n/(r+1)!=a || m/(r+1)!=b);
            next=r+1;sum+=I(r-l+1)*a*b;
        });
        for(ll i=1;i<=min(n,m);++i)want+=I(n/i)*(m/i);
        assert(next==min(n,m)+1 && sum==want);
    }
    ll count=0;QuotientBlocks::run(LLONG_MAX,100LL,[&](ll l,ll r,ll a,ll b){
        assert(l==count+1 && a==LLONG_MAX/r && b==100/r);count=r;
    });assert(count==100);
    cout<<"QuotientBlocks: n=0..2000 exhaustive, 3000 paired brute-force cases, asymmetric LLONG_MAX case PASS\n";
}
int main(int argc,char**argv) {
    u64 seed=argc>1?stoull(argv[1]):20260912;rng.seed(seed);
    cout<<"seed="<<seed<<endl;
    primes();euclid();matrices();gaussian();convolution();blocks();
    cout<<"ALL MATH TESTS PASSED\n";
}
