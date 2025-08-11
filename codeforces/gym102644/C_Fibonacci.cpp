#include<bits/stdc++.h>
using namespace std;
const int MOD = 1e9+7;
#define REP(i,n)  for(int i=0;i<(n);++i)
struct Matrix{
    long long a[2][2];
    Matrix operator *(Matrix other){
        Matrix product{{{0,0},{0,0}}};
        REP(i,2) REP(j,2) REP(k,2){
            product.a[i][k]+=a[i][j]*other.a[j][k];
            product.a[i][k]%=MOD;
        }
        return product;
    }
};
Matrix power(Matrix base, long long exp){
    Matrix res{{{1,0},{0,1}}};
    while(exp>0){
        if(exp&1) res = res*base;
        base = base*base;
        exp>>=1;
    }
    return res;
}
signed main(){
    long long n; cin>>n;
    if(n==0 || n==1){
        cout<<n<<endl;
        return 0;
    }
    Matrix M{{{1,1},{1,0}}};
    Matrix res = power(M,n-1);
    cout <<res.a[0][0] <<endl;
    return 0;
}