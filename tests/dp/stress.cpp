#include "../../dp/digit_dp.hpp"
#include "test_model.hpp"
#include "../../dp/sos_dp.hpp"
using ull=unsigned long long;
mt19937_64 rng;
int ri(int l,int r) { return uniform_int_distribution<int>(l,r)(rng); }
void ck(bool x,const char* msg) { if(!x) { cerr<<msg<<'\n'; abort(); } }
template<class F> ull brute(int l,int r,F ok) {
    ull ans=0;
    for(int x=l;x<=r;++x) ans+=ok(x);
    return ans;
}
void digit() {
    for(int k=1;k<=30;++k) {
        DigitDP dp(k);
        for(int j=0;j<30;++j) {
            int r=ri(0,10000),l=ri(0,r);
            ull ref=brute(l,r,[&](int x) {
                int sum=0;
                for(;x;x/=10) sum+=x%10;
                return sum%k==0;
            });
            ck(dp.range(l,r)==ref,"shipped member functions");
            ck(dp.range(l,r)==ref,"shipped repeat query");
        }
    }
    DigitDP plain(1);
    ck(plain.count(LLONG_MAX)==(1ULL<<63),"shipped full domain");
    cout<<"plain member functions: 900 brute cases + repeat + full domain PASS\n";
    auto all=[](int,bool) { return true; };
    auto stay=[](int,int) { return 1; };
    TestDP d(1);
    ck(d.count(-1,stay,all)==0,"negative bound");
    ck(d.count(LLONG_MIN,stay,all)==0,"minimum bound");
    ck(d.count(LLONG_MAX,stay,all)==(1ULL<<63),"full domain");
    ck(d.range(LLONG_MAX,LLONG_MAX,stay,all)==1,"max singleton");
    ck(d.range(0,0,stay,all)==1,"zero included");
    auto pos=[](int,bool z) { return z; };
    ck(d.count(0,stay,pos)==0,"zero excluded");
    ck(d.count(LLONG_MAX,stay,pos)==ull(LLONG_MAX),"positive domain");
    auto ban=[](int,int) { return 0; };
    ck(d.count(LLONG_MAX,ban,all)==1,"zero skips transition");
    ck(d.count(LLONG_MAX,ban,pos)==0,"all forbidden");
    for(long long p=1;p<=1000000000000000000LL;p*=10) {
        for(long long x:{p-1,p,p+1}) ck(d.count(x,stay,all)==ull(x)+1,"power ten");
        if(p==1000000000000000000LL) break;
    }
    for(int t=0;t<2000;++t) {
        int n=ri(1,10),st=ri(1,n),r=ri(0,4000),l=ri(0,r);
        vector<vector<int>> a(n+1,vector<int>(11));
        vector<int> end(n+1);
        for(int s=1;s<=n;++s) {
            end[s]=ri(0,1);
            for(int v=0;v<=9;++v) a[s][v+1]=ri(0,n);
        }
        bool zero=ri(0,1);
        auto go=[&](int s,int v) { return a[s][v+1]; };
        auto ok=[&](int s,bool z) { return z?bool(end[s]):zero; };
        auto ref=[&](int x) {
            if(x==0) return zero;
            int s=st;
            for(char c:to_string(x)) {
                s=a[s][c-'0'+1];
                if(!s) return false;
            }
            return bool(end[s]);
        };
        TestDP dp(n,st);
        ck(dp.range(l,r,go,ok)==brute(l,r,ref),"random DFA range");
        ck(dp.count(r,go,ok)==brute(0,r,ref),"random DFA prefix");
        ck(dp.range(l,l,go,ok)==ull(ref(l)),"DFA singleton");
        ck(dp.count(r,go,ok)==brute(0,r,ref),"repeat query");
    }
    for(int t=0;t<1000;++t) {
        int k=ri(1,25),r=ri(0,10000),l=ri(0,r);
        TestDP dp(k);
        auto sum=[&](int s,int v) { return (s-1+v)%k+1; };
        auto mod=[&](int s,int v) { return ((s-1)*10+v)%k+1; };
        auto ok=[](int s,bool) { return s==1; };
        ck(dp.range(l,r,sum,ok)==brute(l,r,[&](int x) {
            int s=0; for(;x;x/=10) s+=x%10; return s%k==0;
        }),"digit sum modulus");
        ck(dp.range(l,r,mod,ok)==brute(l,r,[&](int x) {
            return x%k==0;
        }),"number modulus");
        TestDP last(11,11);
        auto go=[](int s,int v) { return s==v+1 || v==4?0:v+1; };
        ck(last.range(l,r,go,all)==brute(l,r,[](int x) {
            string s=to_string(x);
            for(int i=0;i<(int)s.size();++i)
                if(s[i]=='4' || (i && s[i]==s[i-1])) return false;
            return true;
        }),"previous digit and rejection");
    }
    for(int k=1;k<=40;++k) {
        TestDP dp(k);
        auto go=[&](int s,int v) { return ((s-1)*10+v)%k+1; };
        auto ok=[](int s,bool) { return s==1; };
        ck(dp.count(LLONG_MAX,go,ok)==ull(LLONG_MAX)/k+1,"large modulo");
        ck(dp.range(LLONG_MAX-1000,LLONG_MAX,go,ok)==
            ull(LLONG_MAX)/k-ull(LLONG_MAX-1001)/k,"large range");
    }
    cout<<"digit: 2000 random DFA + 1000 problem cases + 64-bit boundaries PASS\n";
}
void sos() {
    for(int t=0;t<1500;++t) {
        int b=ri(0,9),n=1<<b;
        vector<long long> a(n+1); a[0]=123456789;
        for(int m=0;m<n;++m) a[m+1]=ri(-1000000,1000000);
        for(bool sup:{false,true}) for(bool inv:{false,true}) {
            auto f=a; SOSDP::run(f,b,sup,inv);
            ck(f[0]==a[0],"dummy untouched");
            for(int m=0;m<n;++m) {
                long long sum=0;
                for(int s=0;s<n;++s) {
                    if(sup ? (s&m)!=m : (s&m)!=s) continue;
                    int sign=inv && (__builtin_popcount(unsigned(s^m))&1)?-1:1;
                    sum+=sign*a[s+1];
                }
                ck(f[m+1]==sum,"SOS direct subset/superset/Mobius");
            }
            SOSDP::run(f,b,sup,!inv);
            ck(f==a,"SOS round trip");
        }
    }
    int b=18,n=1<<b;
    vector<long long> f(n+1,1); f[0]=-42;
    SOSDP::run(f,b);
    for(int m=0;m<n;++m) ck(f[m+1]==(1LL<<__builtin_popcount(unsigned(m))),"large subset");
    SOSDP::run(f,b,false,true);
    SOSDP::run(f,b,true);
    for(int m=0;m<n;++m) ck(f[m+1]==(1LL<<(b-__builtin_popcount(unsigned(m)))),"large superset");
    vector<__int128_t> wide(5); wide[1]=__int128_t(1)<<90;
    SOSDP::run(wide,2);
    ck(wide[4]==(__int128_t(1)<<90),"128-bit type");
    cout<<"SOS: 1500 arrays x 4 direct oracles + inverse + b=18 PASS\n";
}
int main(int argc,char** argv) {
    ull seed=argc>1?stoull(argv[1]):20260912;
    rng.seed(seed); cout<<"seed="<<seed<<endl;
    digit(); sos(); cout<<"ALL PASS\n";
}
