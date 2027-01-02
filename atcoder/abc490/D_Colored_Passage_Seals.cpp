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
int n,m,y;
vector<vector<pii>> adj;
vi p;
int bfs(int src,int dst,int mask){
    vi dist(n+1,LINF);
    dist[src] = 0;
    queue<pii> q;
    q.push({0,src});
    while(!q.empty()){
        auto [d,node] = q.front(); q.pop();
        if(node==dst) return d;
        for(auto& [nei,c]: adj[node]){
            if((mask>>(c-1)&1) and dist[nei]==LINF){
                dist[nei] = 1+d;
                q.push({1+d,nei});
            } 
        }
    }
    return LINF;
}
// Main Function
void solve() {
    cin>>n>>m>>y;
    p.resize(8); fr(i,8) cin>>p[i];
    adj.assign(n+1,{});
    fr(i,m){
        int u,v,c; cin>>u>>v>>c;
        adj[u].pb({v,c});
        adj[v].pb({u,c});
    }
    int ans = LINF;
    fr(mask,1<<8){
        int cost = 0;
        fr(i,8) if(mask>>i&1) cost+=p[i];
        if(cost<=y) ans = min(ans,bfs(1,n,mask));
    }
    if(ans==LINF) ans = -1;
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}
