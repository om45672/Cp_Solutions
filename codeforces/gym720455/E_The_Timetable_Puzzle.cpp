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
int n,k;
vector<vector<int>> adj;
vi freq;
const int N = 2e5+5;
int dp[N][31][2];
int Mul(int x,int y){
    return (1LL*x*y)%mod;
}
int Add(int x,int y){
    return ((x+y)%mod+mod)%mod;
}
void dfs(int node=0,int par=-1){
    dp[node][0][0] = 1;
    for(int i=1;i<=30;++i) dp[node][i][1] = 1;
    for(auto& child: adj[node]){
        if(child == par) continue;
        dfs(child,node);
        int ndp[31][2] = {0};
        fr(i,31) fr(j,i+1){
            ndp[i][0] = Add(ndp[i][0],Mul(dp[node][j][0],Add(dp[child][i-j][0],dp[child][i-j][1])));
            ndp[i][1] = Add(ndp[i][1],Mul(dp[node][j][1],dp[child][i-j][0]));
        }
        fr(i,31){
            dp[node][i][0] = ndp[i][0];
            dp[node][i][1] = ndp[i][1];
        }
    }
}
// Main Function
void solve() {
    cin>>n;
    adj.assign(n,{});
    for(int i=0;i<=n;++i) memset(dp[i],0,sizeof dp[i]);
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    cin>>k;
    freq.assign(31,0);
    fr(i,k){
        int p,e; cin>>p>>e;
        freq[e]++;
    }
    dfs();
    int res = 1;
    fr(i,31){
        if(freq[i]==0) continue;
        int ways = Add(dp[0][i][0],dp[0][i][1]);
        fr(j,freq[i]) res = Mul(res,ways);
    }
    print(res);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}