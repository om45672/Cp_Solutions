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
vector<vi> adj,dp;
vector<pii> num; 
unordered_map<int,int> in_map; 
int timer;
void get_num(int node=0,int par = -1){
    num[node].ff = timer++;
    for(auto& it: adj[node]){
        if(it==par) continue;
        get_num(it,node);
    }
    in_map[num[node].ff] = num[node].ss = timer++;
}
bool f(int curr = 0,int total = 0){
    if(curr==timer){
        return total == 0;
    }
    int& ans = dp[curr][total];
    if(ans!=-1) return ans;
    auto it = in_map.find(curr);
    if(it==in_map.end()){
        return ans = f(curr+1,total);
    }
    int out = it->second;
    ans = f(out+1,(total+1)%3);
    if(out==curr+1) return ans;
    ans|=f(curr+1,total);
    return ans;
}
// Main Function
void solve() {
    in_map.clear();
    timer = 0;
    cin>>n;
    adj.assign(n,{});
    num.assign(n,{});
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);   
    }
    get_num();
    dp.assign(timer,vi(3,-1));
    f()?yes:no;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}