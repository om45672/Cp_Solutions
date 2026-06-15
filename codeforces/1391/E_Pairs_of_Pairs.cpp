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
vector<vi> depth;
vi parent,vis;
void dfs(int node=1,int par=0,int d=0){
    parent[node] = par;
    vis[node] = 1;
    depth[d].pb(node);
    for (auto &it: adj[node]){
        if(it==par)
            continue;
        if(!vis[it])
        dfs(it, node, 1 + d);
    }
}
// Main Function
void solve() {
    cin >> n >> m;
    adj.assign(n + 1, {});
    depth.assign(n + 1, {});
    parent.assign(n + 1, 0);
    vis.assign(n + 1, 0);
    fr(i,m){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs();
    while(depth.back().empty())
        depth.pop_back();
    vi path;
    int ele = depth.back()[0];
    while(ele!=0){
        path.pb(ele);
        ele = parent[ele];
    }
    int lim = (n + 1) / 2;
    if(sz(path)>=lim){
        cout << "PATH\n";
        cout << sz(path) << '\n';
        for(auto& it: path)
            cout << it << " ";
        cout << '\n';
        return;
    }
    vector<pii> pairs;
    for(auto& vec: depth){
        for (int i = 1; i < sz(vec);i+=2){
            pairs.pb({vec[i], vec[i - 1]});
        }
    }
    cout << "PAIRING\n";
    cout << sz(pairs) << '\n';
    for(auto& [u,v]: pairs)
        cout << u << " " << v << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}