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

// Main Function
void solve() {
    int n; cin>>n;
    vi val(n),cost(n);
    for(auto& it: val) cin>>it;
    vector<vi> adj(n);
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    vi sub(n,1);
    auto get_size = [&](auto&& get_size,int node=0,int par=-1)->void{
        for(auto& nei: adj[node]){
            if(nei==par) continue;
            get_size(get_size,nei,node);
            sub[node]+=sub[nei];
            cost[0]+=(val[nei]^val[node])*sub[nei];
        }
    };
    auto get_cost  = [&](auto&& get_cost,int node=0,int par=-1)->void{
        if(par!=-1){
            cost[node] = cost[par]+(val[node]^val[par])*(n-2*sub[node]);
        }
        for(auto& nei: adj[node]){
            if(nei==par) continue;
            get_cost(get_cost,nei,node);
        }
    };
    get_size(get_size);
    get_cost(get_cost);
    for(auto& it: cost) cout<<it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}