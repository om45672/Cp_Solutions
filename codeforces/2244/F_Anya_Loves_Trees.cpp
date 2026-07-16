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
vector<vector<int>> adj;
vi a;
vector<array<int, 3>> dp;
int n;
void dfs(int node=1){

    if(adj[node].empty()){
        dp[node] = {1, a[node], a[node]};
        return;
    }

    for(auto &it: adj[node])
        dfs(it);

    bool flag = 1;
    int mn = LINF, mx = -1;

    vector<array<int,3>> arr;

    for(auto &it: adj[node]){
        if(!dp[it][0])
            flag = false;
        mn = min(mn, dp[it][1]);
        mx = max(mx, dp[it][2]);

        arr.push_back({it, dp[it][1], dp[it][2]});
        // {child id, min, max}
    }

    if(!flag){
        dp[node] = {0,0,0};
        return;
    }

    auto temp = arr;

    sort(all(temp), [&](auto &x, auto &y){
        return x[1] < y[1];
    });

    int curr = mn;

    for(auto &it: temp){
        if(it[1] != curr){
            dp[node] = {0,0,0};
            return;
        }
        curr = it[2] + 1;
    }

    if(curr != mx + 1){
        dp[node] = {0,0,0};
        return;
    }

    unordered_map<int,int> pos;

    fr(i, sz(temp))
        pos[temp[i][1]] = i;

    int start = pos[arr[0][1]];

    fr(i, sz(arr)){
        if(temp[(start + i) % sz(arr)][1] != arr[i][1]){
            dp[node] = {0,0,0};
            return;
        }
    }

    dp[node] = {1, mn, mx};
}
// Main Function
void solve() {
    cin >> n;
    adj.assign(n+1,{});
    a.assign(n + 1, 0);
    dp.assign(n + 1, {});
    rep(i,2,n){
        int p;
        cin >> p;
        adj[p].pb(i);
    }
    rep(i, 1, n) cin >> a[i];
    dfs();
    if(dp[1][0])
        yes;
    else
        no;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}