#pragma once
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

struct Gauss {
    // a[1..n][1..m+1]; last column is the RHS.
    // status: -1 inconsistent, 0 unique, 1 infinite.
    struct Result {
        int status,rank;
        vector<double> x;
    };
    static Result solve(vector<vector<double>> a,
                        int m, double eps=1e-9) {
        int n=(int)a.size()-1, row=1;
        vector<int> where(m+1);
        for(int c=1;c<=m && row<=n;++c) {
            int p=row;
            for(int i=row+1;i<=n;++i)
                if(abs(a[i][c])>abs(a[p][c])) p=i;
            if(abs(a[p][c])<=eps) continue;
            swap(a[p],a[row]); where[c]=row;
            double v=a[row][c];
            for(int j=c;j<=m+1;++j) a[row][j]/=v;
            for(int i=1;i<=n;++i) if(i!=row) {
                double f=a[i][c];
                for(int j=c;j<=m+1;++j)
                    a[i][j]-=f*a[row][j];
            }
            ++row;
        }
        vector<double> x(m+1);
        for(int c=1;c<=m;++c)
            if(where[c]) x[c]=a[where[c]][m+1];
        for(int i=row;i<=n;++i)
            if(abs(a[i][m+1])>eps)
                return {-1,row-1,{}};
        return {row-1==m?0:1,row-1,x};
    }
};
