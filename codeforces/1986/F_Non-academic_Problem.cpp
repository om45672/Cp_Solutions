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
#define mp make_pair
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
vector<vi> adj;
vector<pair<int,int>> edges;
inline int nc2(int x){
     return x*(x-1)/2;
};
int timer;
vi vis,tin,low,sub;
vector<pii> bridges;
int ans;
void dfs(int node=0,int par = -1){
    vis[node] = 1;
    tin[node] = low[node] = timer;
    ++timer;
    sub[node] = 1;
    for(auto& it: adj[node]){
        if(it==par) continue;
        if(!vis[it]){
            dfs(it,node);
            sub[node]+=sub[it];
            low[node] = min(low[node],low[it]);
            if(low[it]>tin[node]){
                bridges.pb(mp(it,node));
                ans = min(ans,nc2(sub[it])+nc2(n-sub[it]));
            }
        }
        else low[node] = min(low[node],low[it]);
    }
}
// Main Function
void solve() {
    cin>>n>>m;
    timer = 1;
    vis.assign(n,0);
    tin.assign(n,0);
    low.assign(n,0);
    bridges.clear();
    sub.assign(n,0);
    adj.assign(n,{});
    edges.clear();
    fr(i,m){
        int u,v; cin>>u>>v;
        --u,--v;
        edges.pb(mp(u,v));
        adj[u].pb(v);
        adj[v].pb(u);
    }
    ans = nc2(n);
    dfs();
    cout<<ans<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}