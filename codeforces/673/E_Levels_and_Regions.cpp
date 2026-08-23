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
#define vf views::filter
const int MOD = 1e9 + 7;
const int mod = 998244353;
const ld INF = 1e100;
const ll LINF = 1e18;
#define print(x) do{ cout << x << '\n'; return; } while(0)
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
int n,k;
vi t;
const int N = 200'005;
ld dp[51][N];
ld p[N],A[N],B[N];
ld score(int l,int r){
    return A[r] - A[l-1] - p[l-1]*(B[r]-B[l-1]);
}
void dnc(int i,int l,int r,int ql,int qr){
    if(l>r) return ;
    int mid = (l+r)>>1,best=ql;
    dp[i][mid] = INF;
    rep(j,ql,min(mid-1,qr)){
        ld val = dp[i-1][j]+score(j+1,mid);
        if(val<dp[i][mid]){
            dp[i][mid] = val;
            best = j;
        }
    }
    dnc(i,l,mid-1,ql,best);
    dnc(i,mid+1,r,best,qr);
}
// Main Function
void solve() {
    cin>>n>>k;
    t.resize(n+1);
    rep(i,1,n) cin>>t[i];
    fr(i,n+1) dp[0][i] = INF;
    dp[0][0] = 0.0;
    p[0] = A[0] = B[0] = 0;
    rep(i,1,n){
        p[i] = p[i-1] + t[i];
        A[i] = A[i-1] + p[i]/(ld)t[i];
        B[i] = B[i-1] + 1.0L/t[i];
    }
    rep(i,1,k) dnc(i,i,n,i-1,n-1);
    cout<<fixed<<setprecision(10)<<dp[k][n]<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}
