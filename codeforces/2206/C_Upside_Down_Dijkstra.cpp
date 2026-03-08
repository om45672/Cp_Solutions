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
int n, m;
vector<vi> adj;
vi s;
int wt = 2e5 + 5;
// Main Function
void solve() {
    cin >> n >> m;
    adj.assign(n + 1, {});
    s.resize(n);
    vector<pii> edges;
    fr(i, m){
        int u, v;
        cin >> u >> v;
        if(u > v) swap(u, v);
        adj[u].pb(v);
        adj[v].pb(u);
        edges.pb({u, v});
    }
    fr(i, n) cin >> s[i];
    if (s[0] != 1) {
        cout << "impossible\n";
        return;
    }

    vi pos(n + 1, -1);
    fr(i, n) pos[s[i]] = i;
    
    map<pii, int> ans;
    for (int i = 1; i < n; ++i) {
        int latest_p = -1;
        int best_u = -1;
        for (int u : adj[s[i]]) {
            if (pos[u] != -1 && pos[u] < i && pos[u] > latest_p) {
                latest_p = pos[u];
                best_u = u;
            }
        }
        if (best_u == -1) {
            cout << "impossible\n";
            return;
        }
        
        int x = s[i], y = best_u;
        if (x > y) swap(x, y);
        ans[{x, y}] = wt--;
    }
    
    vector<vector<pair<int, ll>>> adj_w(n + 1);
    for (auto& p : edges) {
        ll weight = 1; 
        if (ans.count(p)) weight = ans[p];
        adj_w[p.ff].pb({p.ss, weight});
        adj_w[p.ss].pb({p.ff, weight});
    }
   
    priority_queue<pair<ll, int>> pq;
    vector<bool> vis(n + 1, false);
    pq.push({0LL, 1}); 
    vi sim_S;
    
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        
        if (vis[u]) continue;
        vis[u] = true;
        sim_S.pb(u);
        
        for (auto& edge : adj_w[u]) {
            int v = edge.first;
            ll w = edge.second;
            if (!vis[v]) {
                pq.push({d + w, v});
            }
        }
    }

    if (sim_S == s) {
        for (auto& p : edges) {
            if (ans.count(p)) cout << ans[p] << " ";
            else cout << 1 << " ";
        }
       cout<<endl;
    } else {
        cout << "impossible\n";
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}