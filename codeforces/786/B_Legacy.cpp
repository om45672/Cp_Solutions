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

// Main Function
void solve() {
    int n,q,s; cin>>n>>q>>s;
    vector<vector<pll>> adj(8*n + 5);
    vi leaf(n + 1);
    auto build = [&](this auto&& build, int node, int l, int r) -> void {
        if(l == r) {
            leaf[l] = node;
            adj[node].eb(node + 4*n, 0);
            adj[node + 4*n].eb(node, 0);
            return;
        }
        int mid = (l+r)>>1;
        adj[node].eb(2*node, 0);
        adj[node].eb(2*node+1, 0);
        adj[2*node + 4*n].eb(node + 4*n, 0);
        adj[2*node+1 + 4*n].eb(node + 4*n, 0);
        build(2*node, l, mid);
        build(2*node+1, mid+1, r);
    };
    
    auto add_edge = [&](this auto&& add, int node, int l, int r, int ql, int qr, int v, int w, int type) -> void {
        if(l > qr or r < ql) return;
        if(l >= ql and r <= qr) {
            if(type == 2) adj[leaf[v]].eb(node, w);  
            else adj[node + 4*n].eb(leaf[v], w);
            return;
        }
        int mid = (l+r)>>1;
        add(2*node, l, mid, ql, qr, v, w, type);
        add(2*node+1, mid+1, r, ql, qr, v, w, type);
    };

    build(1, 1, n);

    fr(_,q){
        int t; cin>>t;
        if(t==1){
            int v,u,w; cin>>v>>u>>w;
            adj[leaf[v]].eb(leaf[u], w);
        } else if(t==2){
            int v,l,r,w; cin>>v>>l>>r>>w;
            add_edge(1, 1, n, l, r, v, w, 2);
        } else{
            int v,l,r,w; cin>>v>>l>>r>>w;
            add_edge(1, 1, n, l, r, v, w, 3);
        }
    }

    vector<ll> dist(8*n + 5, LINF);
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    
    dist[leaf[s]] = 0;
    pq.push({0, leaf[s]});

    while(!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if(d > dist[u]) continue;
        for(auto& [v, w] : adj[u]) {
            if(dist[v] > d + w) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }

    rep(i,1,n){
        ll ans = dist[leaf[i]];
        if(ans == LINF) ans = -1;
        cout << ans << " \n"[i==n];
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}