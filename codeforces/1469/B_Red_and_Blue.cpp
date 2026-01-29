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
int n,m;
vi r,b;
int dp[101][101];
int f(int i=0,int j=0){
    if(i==n and j==m) return 0;
    int& ans = dp[i][j];
    if(ans!=-1) return ans;
    ans = 0;
    if(i<n){
        ans = max(ans,r[i]+f(i+1,j));
    }
    if(j<m){
        ans = max(ans,b[j]+f(i,j+1));
    }
    return ans;
}
// Main Function
void solve() {
    memset(dp,-1,sizeof dp);
    cin>>n;
    r.resize(n);
    fr(i,n) cin>>r[i];
    cin>>m;
    b.resize(m);
    fr(i,m) cin>>b[i];
    print(f());
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}