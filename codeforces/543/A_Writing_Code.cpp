#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
// #define int long long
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
int n,m,b,mod;
vi a;
inline int add(int x,int y){
    return (x+y)%mod;
}
inline int mul(int x,int y){
    return (x*y)%mod;
}
// Main Function
void solve() {
    cin>>n>>m>>b;
    cin>>mod;
    a.resize(n);
    fr(i,n) cin>>a[i];
    vector<vi>  dp(m+1,vi(b+1,0));
    dp[0][0] = 1;
    fr(i,n) rep(lines,1,m) rep(bugs,a[i],b) dp[lines][bugs] = add(dp[lines][bugs],dp[lines-1][bugs-a[i]]);
    int ans = 0;
    rep(i,0,b) ans = add(ans,dp[m][i]);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}