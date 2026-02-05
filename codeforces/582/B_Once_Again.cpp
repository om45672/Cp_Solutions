#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
// #define ll long long
// #define rep(i,a,b) for(int i=a;i<=b;++i)
// const int MOD = 1e9+7;

struct Matrix{
    int n,m;
    vector<vector<int>> mat;
    Matrix(int n,int m): n(n), m(m), mat(n,vector<int>(m,-LINF)){}
    
    static Matrix identity(int n){
        Matrix I(n,n);
        fr(i,n) fr(j,n){
            if(i==j) I.mat[i][j] = 0;
            else I.mat[i][j] = -LINF;
        }
        return I;
    }

    Matrix operator*(const Matrix& other) const{
        assert(m==other.n);
        Matrix product(n,other.m);
        rep(i,0,n-1) rep(j,0,other.m-1) rep(k,0,m-1)
            product.mat[i][j] = max(product.mat[i][j],1LL * mat[i][k] + other.mat[k][j]);
        return product;
    }

    Matrix pow(ll expo) const {
        assert(n==m);
        Matrix res = identity(n);
        Matrix base = *this;
        while(expo){
            if(expo & 1) res = res * base;
            base = base * base;
            expo >>= 1;
        }
        return res;
    }
};

// Usage Example:
// int main() {
//     Matrix A(2, 2);
//     A.mat = {{1, 1}, {1, 0}};
//     ll n = 10;
//     Matrix B = A.pow(n);
//     rep(i,0,1){ rep(j,0,1) cout << B.mat[i][j] << ' '; cout << endl; }
// }
// Main Function
void solve() {
    int n,t; cin>>n>>t;
    vi a(n);
    Matrix T(n,n);
    fr(i,n) cin>>a[i];
    fr(s,n) fr(i,n){
        if(a[i]<a[s]) T.mat[s][i] = -LINF;
        else{
            T.mat[s][i] = 1;
            for(int j=0;j<i;++j){
                if(a[j]<=a[i]) T.mat[s][i] = max(T.mat[s][i],1+T.mat[s][j]);
            }
        }
    }
    T = T.pow(t);
    int res = 0;
    fr(i,n) fr(j,n) res = max(res,T.mat[i][j]);
    print(res);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}