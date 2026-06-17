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
const int N = 1e5 + 5;
const int LOG = 20;
int up[LOG][N];
int n;
vi adj[N], depth[N];
int par[N],tin[N],tout[N],d[N];
int timer = 0;
void dfs(int node=1,int p=0){
    tin[node] = ++timer;
    depth[d[node]].pb(tin[node]);
    for(auto& it: adj[node]){
        d[it] = 1 + d[node];
        dfs(it, node);
    }
    tout[node] = timer;
}
// Main Function
void solve() {
    cin >> n;
    vi roots;
    rep(i,1,n){
        int r;
        cin >> r;
        par[i] = r;
        up[0][i] = r;
        if(r==0)
            roots.pb(i);
        else
            adj[r].pb(i);
    }
    rep(i,1,LOG-1)
        rep(j, 1, n) up[i][j] = up[i - 1][up[i - 1][j]];
    for (auto &it: roots){
        d[it] = 0;
        dfs(it);
    }
    fr(i, n) sort(all(depth[i]));
    int m;
    cin >> m;
    fr(i,m){
        int v, p;
        cin >> v >> p;
        if(p>d[v]){
            cout << 0 << " \n"[i==m-1];
            continue;
        }
        auto &vec = depth[d[v]];
        for (int i = LOG - 1; i >= 0;--i){
            if(p&(1LL<<i))
            v = up[i][v];
        }
        int ans = upper_bound(all(vec), tout[v]) - lower_bound(all(vec), tin[v]);
        cout << ans - 1 << " \n"[i==m-1];
    }

}
signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}