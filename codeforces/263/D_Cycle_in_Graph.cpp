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

// Main Function
void solve() {
    int n, m,k;
    cin >> n >> m >> k;
    vector<vi> adj(n+1);
    fr(i,m){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    vi depth(n + 1, 0);
    vi vis(n+1,0);
    vi par(n + 1, 0);
    auto dfs = [&](this auto&& dfs,int node=1,int p=0)->void{
        vis[node] = 1;
        for(auto& it: adj[node]){
            if(it==p)
                continue;
            if(!vis[it]){
                par[it] = node;
                depth[it] = 1 + depth[node];
                dfs(it, node);
            } else if(depth[node]-depth[it]+1>k){
                vi cyc;
                int x = node;
                while(x!=it){
                    cyc.pb(x);
                    x = par[x];
                }
                cyc.pb(it);
                cout << sz(cyc) << '\n';
                for(auto& ele: cyc)
                    cout << ele << " ";
                cout << '\n';
                exit(0);
            }
        }
    };
    dfs();
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}