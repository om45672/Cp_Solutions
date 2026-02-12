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
int n,m; 
vector<vector<pii>> adj;
// Main Function
void solve() {
    cin>>n>>m;
    adj.assign(n+1,{});
    fr(i,m){
        int u,v,w; cin>>u>>v>>w;
        adj[u].pb({v,w});
        adj[v].pb({u,w});
    }
    priority_queue<pii,vector<pii>,greater<>> pq;
    pq.push({0,1});
    vi dist(n+1,LINF); dist[1] = 0;
    vi par(n+1,0);
    bool found = 0;
    while(!pq.empty()){
        auto [d,node] = pq.top(); pq.pop();
        if(dist[node]<d) continue;
        if(node==n){
            found = 1;
            break;
        }
        for(auto& [nei,wt]: adj[node]){
            int ndist = d+wt;
            if(ndist<dist[nei]){
                dist[nei] = ndist;
                par[nei] = node;
                pq.push({ndist,nei});
            }
        }
    }
    if(!found) print(-1);
    vi path;
    int curr = n;
    while(curr){
        path.pb(curr);
        curr = par[curr];
    }
    reverse(all(path));
    for(auto& it: path) cout<<it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}