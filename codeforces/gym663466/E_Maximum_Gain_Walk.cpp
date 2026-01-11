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
vi val,dp;
vector<vector<pii>> adj;
int s;
void dfs1(int u,int par=-1){
    dp[u] = val[u];
    for(auto& [v,w]: adj[u]){
        if(v==par) continue;
        dfs1(v,u);
        if(dp[v]>2*w){
            dp[u]+=dp[v]-2*w;
        }
    }
}
int ans;
void dfs2(int u,int par,int curr) {
    ans = max(ans,curr);
    for(auto& [v,w]: adj[u]){
        if(v==par) continue;
        int rm = max(0LL,dp[v]-2*w);
        int add = dp[v]-w;
        int res = curr-rm+add;
        dfs2(v,u,res);
    }
}
// Main Function
void solve() {
    cin>>n;
    val.resize(n);
    for(auto& it: val) cin>>it;
    adj.assign(n,{});
    fr(i,n-1){
        int u,v,w; cin>>u>>v>>w;
        --u,--v;
        adj[u].pb({v,w});
        adj[v].pb({u,w});
    }
    int s; cin>>s;
    --s;
    dp.assign(n,0);
    dfs1(s);
    ans =0;
    dfs2(s,-1,dp[s]);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}