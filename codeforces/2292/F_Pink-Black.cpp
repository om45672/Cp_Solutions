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
#define vf views::filter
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
vector<vector<array<int, 3>>> adj;
vector<array<int, 3>> depth, vis;

bool dfs(int node, int par = -1, int d = 1, int last_col = 0) {
    depth[node][last_col] = d;
    vis[node][last_col] = 1;
    bool poss = false;
    for (auto& [nei, col, id] : adj[node]) {
        if (id == par or col == last_col) continue;
        if (!vis[nei][col]) {
            poss |= dfs(nei, id, 1 + d, col);
        } else if (depth[nei][col] > 0) {
            poss = true;
        }
    }
    depth[node][last_col] = 0;
    return poss;
}

// Main Function
void solve() {
    cin >> n >> m;
    adj.assign(n, {});
    depth.assign(n, {0, 0, 0});
    vis.assign(n, {0, 0, 0});
    vi p(n);
    iota(all(p), 0);
    auto find = [&](this auto&& find, int x) -> int { return p[x] == x ? x : p[x] = find(p[x]); };

    fr(i, m) {
        int u, v, c;
        cin >> u >> v >> c;
        --u, --v;
        adj[u].pb({v, c, i});
        adj[v].pb({u, c, i});
        p[find(u)] = find(v);
    }

    vi has_cycle(n, 0);
    fr(i, n) {
        for (int c : {1, 2}) {
            if (!vis[i][c] and dfs(i, -1, 1, c)) {
                has_cycle[find(i)] = 1;
            }
        }
    }
    print(accumulate(all(has_cycle), 0LL));
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}