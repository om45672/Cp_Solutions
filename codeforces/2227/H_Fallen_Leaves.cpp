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
vector<vi> adj;
vi is_leaf;
// Main Function
void solve() {
    cin>>n;
    adj.assign(n, {});
    is_leaf.assign(n, 0);
    int total = 0;
    fr(i,n-1){
        int u, v;
        cin >> u >> v;
        --u, --v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    fr(i,n){
        if(sz(adj[i])==1){
            is_leaf[i] = 1;
            total ++;
        }
    }
    vi subtree(n, 0);
    int ans = 0;
    auto dfs1 = [&](auto &&dfs, int node=0, int par=-1) -> void {
        subtree[node] = is_leaf[node];
        for(auto& it: adj[node]){
            if(it==par)
                continue;
            dfs(dfs, it, node);
            if(subtree[it]&1)
                ans++;
            subtree[node] += subtree[it];
        }
    };
    dfs1(dfs1);
    if(total%2==0)
        print(ans);
    int mini = LINF;
    auto dfs2 = [&](auto &&dfs, int node, int par, int ans) -> void {
        if(is_leaf[node])
            mini = min(mini, ans);
        for(auto& it: adj[node]){
            if(it==par)
                continue;
            int add = subtree[it] % 2 == 0 ? 1 : -1;
            dfs(dfs, it, node, ans + add);
        }
    };  
    dfs2(dfs2, 0, -1, ans);
    print(mini);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}