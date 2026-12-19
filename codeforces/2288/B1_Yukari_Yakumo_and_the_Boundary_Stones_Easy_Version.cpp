#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
#define vf views::filter
const int MOD = 1e9 + 7;
const int mod = 998244353;
const int INF = 1e9;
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
int dp[51][105][105];
int x,y,n;
string s;
int f(int idx,int x,int y){
    if(idx==n) return x+y;
    int& ans = dp[idx][x][y];
    if(ans!=-1) return ans;
    ans = max(ans,x+y);
    if(s[idx]=='-'){
        if(x) ans = max(ans,f(idx+1,x-1,y));
        if(y) ans = max(ans,f(idx+1,x+1,y-1));
    } else {
        if(x) ans = max(ans,f(idx+1,x-1,y+1));
        if(y) ans = max(ans,f(idx+1,x,y+1));
    }
    return ans;
}
// Main Function
void solve() {
    cin>>x>>y>>n;
    cin>>s;
    memset(dp,-1,sizeof dp);
    print(f(0,x,y));
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}