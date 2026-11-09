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
    priority_queue<array<int,4>,vector<array<int,4>>,greater<>> pq;
    pq.push({0,1,0,0});
    vector dist(n+1,vector(2,vi(2,LINF)));
    dist[1][0][0] = 0;
    while(!pq.empty()){
        auto [wt,node,rm,dbl] = pq.top(); pq.pop();
        if(dist[node][rm][dbl]!=wt) continue;
        for(auto& [nei,wt]: adj[node]){
            if(dist[nei][rm][dbl]>dist[node][rm][dbl]+wt){
                dist[nei][rm][dbl] = dist[node][rm][dbl]+wt;
                pq.push({dist[nei][rm][dbl],nei,rm,dbl});
            }
            if((rm==0) and dist[nei][1][dbl]>dist[node][rm][dbl]){
                dist[nei][1][dbl] = dist[node][rm][dbl];
                pq.push({dist[nei][1][dbl],nei,1,dbl});
            }
            if((dbl==0) and dist[nei][rm][1]>dist[node][rm][dbl]+2*wt){
                dist[nei][rm][1] = dist[node][rm][dbl]+2*wt;
                pq.push({dist[nei][rm][1],nei,rm,1});
            }
            if(rm == 0 && dbl == 0) {
                if(dist[nei][1][1] > dist[node][rm][dbl] + wt) {
                    dist[nei][1][1] = dist[node][rm][dbl] + wt;
                    pq.push({dist[nei][1][1], nei, 1, 1});
                }
            }
        }
    }
    rep(i,2,n) cout<<dist[i][1][1]<<" \n"[i==n];
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}