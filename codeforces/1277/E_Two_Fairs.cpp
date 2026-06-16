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
int n, m, a, b;
vector<vi> adj;
vi visa, visb;
// Main Function
void solve() {
    cin >> n >> m >> a >> b;
    adj.assign(n + 1, {});
    visa.assign(n + 1, 0);
    visb.assign(n + 1, 0);
    fr(i,m){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    auto dfs = [&](int s, int ban, vi &vis) -> void {
        vi arr;
        arr.pb(s);
        vis[s] = 1;
        while(!arr.empty()){
            int u = arr.back();
            arr.pop_back();
            for(auto& v: adj[u]){
                if(v==ban or vis[v])
                    continue;
                vis[v] = 1;
                arr.pb(v);
            }
        }
    };
    dfs(a, b, visa);
    dfs(b, a, visb);
    int x = 0, y = 0;
    rep(i,1,n){
        if(i!=a and visa[i] and !visb[i])
            x++;
        if(i!=b and visb[i] and !visa[i])
            y++;
    }
    print(x * y);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}