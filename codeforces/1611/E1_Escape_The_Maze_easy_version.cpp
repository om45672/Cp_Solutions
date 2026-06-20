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
int n, k;
vector<vi> adj;
// Main Function
void solve() {
    cin >> n >> k;
    adj.assign(n + 1, {});
    vi dist(n + 1, INF);
    queue<int> q;
    fr(i,k){
        int x;
        cin >> x;
        dist[x] = 0;
        q.push(x);
    }
    fr(i,n-1){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    while(!q.empty()){
        auto node = q.front();
        q.pop();
        for(auto& nei: adj[node]){
            if(dist[nei]>dist[node]+1){
                dist[nei] = 1 + dist[node];
                q.push(nei);
            }
        }
    }
    auto dfs = [&](this auto&& dfs,int node=1,int par=0,int time=0)->int{
        if(dist[node]<=time)
            return 1;
        if(node!=1 and sz(adj[node])==1)
            return -1;
        int ans = 0;
        for(auto& nei: adj[node]){
            if(nei==par)
                continue;
            int res = dfs(nei,node,1+time);
            if(res==-1)
                return -1;
            ans += res;
        }
        return ans;
    };
    (dfs()==-1)?yes:no;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}