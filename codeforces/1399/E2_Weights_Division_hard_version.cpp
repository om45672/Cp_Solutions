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
int n,s;
vector<vector<array<int,3>>> adj;
int total;
priority_queue<array<int,3>> pq1,pq2;
int dfs(int node=1,int par=0){
    int leaves = 0;
    bool is_leaf = 1;
    for(auto& [nei,wt,cost]: adj[node]){
        if(nei==par) continue;
        is_leaf = 0;
        int ch = dfs(nei,node);
        leaves+=ch;
        total+=wt*ch;
        int diff = (wt-(wt/2))*ch;
        if(cost==1){
            pq1.push({diff,wt,ch});
        } else{
            pq2.push({diff,wt,ch});
        }
    }
    return leaves+is_leaf;
}
// Main Function
void solve() {
    cin>>n>>s;
    adj.assign(n+1,{});
    fr(i,n-1){
        int u,v,w,c; cin>>u>>v>>w>>c;
        adj[u].pb({v,w,c});
        adj[v].pb({u,w,c});
    }
    total = 0;
    while(!pq1.empty()) pq1.pop();
    while(!pq2.empty()) pq2.pop();
    dfs();
    vi v1 = {0},v2={0};
    while(!pq1.empty()){
        auto [diff,wt,ch] = pq1.top(); pq1.pop();
        if(diff==0) break;
        v1.pb(v1.back()+diff);
        wt/=2;
        int ndiff = (wt-(wt/2))*ch;
        pq1.push({ndiff,wt,ch});
    }
    while(!pq2.empty()){
        auto [diff,wt,ch] = pq2.top(); pq2.pop();
        if(diff==0) break;
        v2.pb(v2.back()+diff);
        wt/=2;
        int ndiff = (wt-(wt/2))*ch;
        pq2.push({ndiff,wt,ch});
    }
    int ans = LINF,pos=sz(v2)-1;
    fr(i,sz(v1)){
        while(pos>0 and total-v1[i]-v2[pos-1]<=s) --pos;
        if(total-v1[i]-v2[pos]<=s) ans = min(ans,i+2*pos);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}