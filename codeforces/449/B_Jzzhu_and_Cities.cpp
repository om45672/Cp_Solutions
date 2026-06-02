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
int n,m,k;
vector<vector<array<int,3>>> adj;
int dij(){
    vi dist(n, LINF);
    vi used(n, 0);
    priority_queue<pii, vector<pii>, greater<>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    while(!pq.empty()){
        auto [d, node] = pq.top();
        pq.pop();
        if(dist[node]<d)
            continue;
        for(auto& [nei,neid,train]: adj[node]){
            int nd = d + neid;
            if(nd<dist[nei]){
                dist[nei] = nd;
                used[nei] = train;
                pq.push({nd, nei});
            } else if(nd==dist[nei] and used[nei] and !train){
                used[nei] = 0;
            }
        }
    }
    return k-accumulate(all(used), 0LL);
}
// Main Function
void solve() {
    cin >> n >> m >> k;
    adj.assign(n, {});
    fr(i,m){
        int u, v, w;
        cin >> u >> v >> w;
        --u, --v;
        adj[u].pb({v,w,0});
        adj[v].pb({u,w,0});
    }
    fr(i,k){
        int src, dist;
        cin >> src >> dist;
        --src;
        adj[0].pb({src,dist, 1});
    };
    print(dij());
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}