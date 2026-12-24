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
        if(a[u]==a[v]){
            adj[u].pb(v);
            adj[v].pb(u);
            indeg[u]++;
            indeg[v]++;
        } else if(a[u]<a[v]){
            adj[u].pb(v);
            indeg[v]++;
        } else {
            adj[v].pb(u);
            indeg[u]++;
        }
    }
    int rem = n;
    queue<int> q;
    fr(i,n) if(!indeg[i] and deg[i]==1) q.push(i);
    while(!q.empty()){
        auto node = q.front(); q.pop();
        --rem;
        for(auto& it: adj[node]){
            --deg[it];
            if(!--indeg[it] and deg[it]==1) q.push(it);
        }
    }
    rem = max(rem,1LL);
    print(rem);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}