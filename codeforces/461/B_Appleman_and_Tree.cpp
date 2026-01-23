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
inline int add(int x,int y){
    x+=y;
    if(x>=MOD) x-=MOD;
    return x;
}
inline int mul(int x,int y){
    return x*y%MOD;
}
int n;
vi col;
vector<vi> adj;
vector<array<int,3>> dp;
void dfs(int node =0,int par =-1){
    dp[node] = {0,0,0};
    if(col[node]==1) dp[node][1] = 1;
    else dp[node][0] = 1;
    for(auto& it: adj[node]){
        if(it==par) continue;
        dfs(it,node);
        array<int,3> ndp = {0,0,0};
        fr(i,3) fr(j,3){
            if(dp[node][i]==0 or dp[it][j]==0) continue;
            int ni = min(2LL,i+j);
            ndp[ni]  = add(ndp[ni],mul(dp[node][i],dp[it][j]));
        }
        if(dp[it][1]){
            fr(i,3) ndp[i] = add(ndp[i],mul(dp[node][i],dp[it][1]));
        }
        dp[node] = ndp;
    }
}
// Main Function
void solve() {
    cin>>n;
    adj.assign(n,{});
    col.resize(n);
    dp.resize(n);
    rep(i,1,n-1){
        int p; cin>>p;
        adj[p].pb(i);
        adj[i].pb(p);
    } 
    for(auto& it: col) cin>>it;
    dfs();
    cout<<dp[0][1]<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}