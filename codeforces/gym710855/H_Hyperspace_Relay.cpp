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
int n,m,k,s,t;
vi dij(int src,vector<vector<pii>>& adj){
    vi dist(n,LINF);
    dist[src] = 0;
    priority_queue<pii,vector<pii>,greater<>> pq;
    pq.push({0,src});
    while(!pq.empty()){
        auto [cd,node] = pq.top(); pq.pop();
        if(dist[node]<cd) continue;
        for(auto& [nei,nd]: adj[node]){
            int nw = cd+nd;
            if(nw<dist[nei]){
                dist[nei] = nw;
                pq.push({nw,nei});
            }
        }
    }
    return dist;
};
// Main Function
void solve() {
    cin>>n>>m>>k>>s>>t;
    vector<vector<pii>> adj(n);
    fr(i,m){
        int a,b,w; cin>>a>>b>>w;
        --a,--b;
        adj[a].pb({b,w});
        adj[b].pb({a,w});
    }
    vi d1 = dij(s-1,adj);
    vi d2 = dij(t-1,adj);
    int m1 = LINF,m2=LINF;
    fr(i,k){
        int x; cin>>x;
        m1 = min(m1,d1[x-1]);
        m2 = min(m2,d2[x-1]);
    }
    print(min(d1[t-1],m1+m2+k));
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}