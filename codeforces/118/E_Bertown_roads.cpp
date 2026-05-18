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
const int N = 3e5 + 5;
vector<pii> g[N],span_edges,black;
bool vis[N];
int depth[N], dp[N];
bool bridge = 0;
void dfs(int u,int pe=-1){
    vis[u] = 1;
    for(auto& [v,id]: g[u]){
        if(id==pe)
            continue;
        if(!vis[v]){
            span_edges.pb({u, v});
            depth[v] = depth[u] + 1;
            dfs(v, id);
            dp[u] += dp[v];
            if(dp[v]==0){
                bridge = 1;
            }
        } else if(depth[v]<depth[u]){
            black.pb({u, v});
            dp[u]++;
            dp[v]--;
        }
    }
}

// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m;++i){
        int u, v;
        cin >> u >> v;
        g[u].pb({v, i});
        g[v].pb({u, i});
    }
    bool flag = 0;
    rep(i,1,n){
        if(!vis[i]){
            if(flag)
                print(0);
            flag = 1;
            dfs(i);
        }
    }
    if(bridge)
        print(0);
    for(auto& [u,v]: span_edges){
        cout << u << " " << v << '\n';
    }
    for(auto& [u,v]: black){
        cout << u << " " << v << '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}