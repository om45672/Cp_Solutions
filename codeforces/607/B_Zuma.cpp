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
int n;
vi a;
int dp[501][501];
int f(int i,int j){
    if(i>j) return 0;
    if(i==j) return 1;
    int& ans = dp[i][j];
    if(ans!=-1) return ans;
    ans = 1+f(i+1,j);
    rep(k,i+1,j){
        if(a[i]==a[k]){
            int cost = max(1LL,f(i+1,k-1));
            ans = min(ans,cost+f(k+1,j));
        }
    }
    return ans;
}
// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    fr(i,n) cin>>a[i];
    memset(dp,-1,sizeof dp);
    cout<<f(0,n-1)<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}