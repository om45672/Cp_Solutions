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
int n;
vector<vi> adj;
using T = tuple<int,int,vi>;
T get_dist(int node){
    vi dist(n,LINF),vis(n,0);
    queue<int> q;
    dist[node] = 0;
    q.push(node);
    while(!q.empty()){
        int nn = q.front(); 
        q.pop();
        if(vis[nn]) continue;
        vis[nn] =1;
        for(auto& it: adj[nn]){
            if(!vis[it]){
                dist[it]  = 1+dist[nn];
                q.push(it);
            }
        }
    }
    int maxi = -1;
    int maxi_ele = node;
    fr(i,n){
        if(dist[i]>maxi){
            maxi = dist[i];
            maxi_ele = i;
        }
    }
    return {maxi_ele,maxi,dist};
};
// Main Function
void solve() {
    cin>>n;
    adj.assign(n,{});
    fr(i,n-1){
        int u,v; cin>>u>>v;
         --u,--v;
         adj[u].pb(v);
         adj[v].pb(u);
    }
    auto [a,p,q] = get_dist(0);
    auto [b,ans,distA] = get_dist(a);
    auto [r,s,distB] = get_dist(b);
    fr(i,n){
        int ecc = max(distA[i],distB[i]);
        cout<<max(ans,ecc+1)<<endl; 
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}