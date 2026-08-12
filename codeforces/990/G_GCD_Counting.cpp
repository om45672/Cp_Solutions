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
int n;
vi a;
vector<vi> adj;
//should be doable by LSA + Sack , notsure about the tc...
const int N = 2e5+5;
int ans[N];
map<int,int> dfs(int node=0,int par=-1){
    map<int,int> curr;
    curr[a[node]] = 1;
    ans[a[node]]++;
    for(auto& it: adj[node]){
        if(it==par) continue;
        map<int,int> child = dfs(it,node);
        for(auto& [v1,f1]: child){
            for(auto& [v2,f2]: curr){
                ans[gcd(v1,v2)]+=f1*f2;
            }
        }
        for(auto& [v,f]: child) curr[gcd(a[node],v)]+=f;
    }
    return curr;
}

// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    adj.assign(n,{});
    fr(i,n) cin>>a[i];
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs();
    rep(i,1,N-5) if(ans[i]) cout<<i<<" "<<ans[i]<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}