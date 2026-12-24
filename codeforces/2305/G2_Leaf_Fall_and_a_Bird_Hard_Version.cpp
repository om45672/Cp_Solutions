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
    int n; cin>>n;
    vi a(n); fr(i,n) cin>>a[i];
    vi indeg(n,0),deg(n,0);
    vector<vi> adj(n);
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        deg[u]++,deg[v]++;
        adj[u].pb(v);
        adj[v].pb(u);
        if(a[u]==a[v]){
            indeg[u]++;
            indeg[v]++;
        } else if(a[u]<a[v]){
            indeg[v]++;
        } else {
            indeg[u]++;
        }
    }
    int rem = n;
    vi vis(n,0),dist(n,-1);
    queue<int> q;
    fr(i,n) if(!indeg[i] and deg[i]==1) q.push(i);
    while(!q.empty()){
        auto node = q.front(); q.pop();
        vis[node] = 1;
        --rem;
        for(auto& it: adj[node]){
            --deg[it];
            if(!--indeg[it] and deg[it]==1) q.push(it);
        }
    }
    fr(i,n) if(!vis[i]){
        dist[i] = 0;
        q.push(i);
    }
    while(!q.empty()){
        auto node = q.front(); q.pop();
        for(auto& it: adj[node]){
            if(dist[it]==-1){
                dist[it] = 1+dist[node];
                q.push(it);
            }
        }
    }
    fr(i,n) cout<<rem+dist[i]<<" \n"[i==n-1];
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}