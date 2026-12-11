#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct AC {
    static constexpr int A=26;
    static constexpr char B='a';
    vector<array<int,A>> go;
    vector<int> fail,ord,end;
    AC():go(2),fail(2),ord(1),end(1) {}
    int add(const string& s) {
        assert(!s.empty());
        int u=1;
        for(char ch:s) {
            int c=int(ch)-B;
            assert(0<=c && c<A);
            if(!go[u][c]) {
                go[u][c]=go.size();
                go.push_back({});
                fail.push_back(0);
            }
            u=go[u][c];
        }
        end.push_back(u);
        return (int)end.size()-1;
    }
    void build() {
        fill(fail.begin(),fail.end(),0);
        fail[1]=1; ord.assign(1,0);
        for(int c=0;c<A;++c) {
            int& v=go[1][c];
            if(v) { fail[v]=1; ord.push_back(v); }
            else v=1;
        }
        for(int i=1;i<(int)ord.size();++i) {
            int u=ord[i];
            for(int c=0;c<A;++c) {
                int& v=go[u][c];
                if(v) {
                    fail[v]=go[fail[u]][c];
                    ord.push_back(v);
                } else v=go[fail[u]][c];
            }
        }
    }
    vector<int> count(const string& t) const {
        vector<int> cnt(go.size());
        int u=1;
        for(char ch:t) {
            int c=int(ch)-B;
            assert(0<=c && c<A);
            u=go[u][c];
            ++cnt[u];
        }
        for(int i=(int)ord.size()-1;i>=1;--i)
            cnt[fail[ord[i]]]+=cnt[ord[i]];
        int m=(int)end.size()-1;
        vector<int> res(m+1);
        for(int i=1;i<=m;++i) res[i]=cnt[end[i]];
        return res;
    }
};
