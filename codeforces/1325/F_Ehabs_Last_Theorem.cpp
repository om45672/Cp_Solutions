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
int n, m;
vector<vi> adj;
vector<vi> layer;
vi par,vis,depth;
void dfs1(int node=1,int p=0,int d=0){
    vis[node] = 1;
    layer[d].pb(node);
    for(auto& it: adj[node]){
        if(it==p)
            continue;
        if(!vis[it])
            dfs1(it, node, 1 + d);
    }
}
// Main Function
void solve() {
    cin >> n >> m;
    adj.assign(n + 1, {});
    layer.assign(n + 1, {});
    par.assign(n + 1, 0);
    vis.assign(n + 1, 0);
    depth.assign(n + 1, 0);
    fr(i,m){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    int B = ceil(sqrt(n));
    auto dfs = [&](this auto&& dfs,int node=1,int p=0)->void{
        vis[node] = 1;
        for(auto& it: adj[node]){
            if(it==p)
                continue;
            if(!vis[it]){
                par[it] = node;
                depth[it] = 1 + depth[node];
                dfs(it, node);
            }
            else if(depth[node]-depth[it]+1>=B){
                vi cyc;
                int x = node;
                while(x!=it){
                    cyc.pb(x);
                    x = par[x];
                }
                cyc.pb(it);
                cout << 2 << '\n';
                cout << sz(cyc) << '\n';
                for(auto& y: cyc)
                    cout << y << " ";
                cout << '\n';
                exit(0);
            }
        }
    };
    dfs();
    vis.assign(n + 1, 0);
    dfs1();
    vi ans;
    vis.assign(n + 1, 0);
    while(sz(layer)){
        auto vec = layer.back();
        layer.pop_back();
        if(vec.empty()) continue;
        for(auto& it: vec){
            if(!vis[it]){
                vis[it] = 1;
                ans.pb(it);
                for(auto& nei: adj[it])
                    vis[nei] = 1;
            }
        }
    }
    assert(sz(ans) >= B);
    ans.resize(B);
    cout << 1 << '\n';
    for (auto &node: ans)
        cout << node << " ";
    cout << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}