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
int n;
vector<vi> adj;
string s;

/*
    observatons

    <=> if their is an edge b/w S & P then it's forced
    <=> we have choices for S & C , p & C
    <=> we have to remove some edges such that no connected comp
        has both P and S, and the removed edges have to be min

    comp types (dp states)
    T1: P & C
    T2: S & C
    T0: C

    dp[node][compstate] = min cut inside that subtree to achieve this state

    merging two childs ->
        -> 1 + 1 = 1
        -> 2 + 2 = 2
        -> 0 + x = x
        -> 1 + 2 = can't merge
*/

array<int,3> dfs(int node=0,int par=-1){
    array<int, 3> dp = {INF,INF,INF};
    if(s[node]=='C')
        dp[0] = 0;
    else if(s[node]=='P')
        dp[1] = 0;
    else
        dp[2] = 0;
    for(auto& it: adj[node]){
        if(it==par)
            continue;
        auto ch = dfs(it, node);
        array<int, 3> ndp = {INF, INF, INF};
        fr(i,3)
         fr(j,3){
            if(dp[i]>=INF or ch[j]>=INF)
                continue;
            // cut
            ndp[i] = min(ndp[i], dp[i] + ch[j] + 1);
            // merge
            int res;
            if(i==0)
                res = j;
            else if(j==0)
                res = i;
            else if(i==j)
                res = i;
            else
                res = -1;
            if(res!=-1)
                ndp[res] = min(ndp[res], dp[i] + ch[j]);
        }
        dp.swap(ndp);
    }
    return dp;
}

// Main Function
void solve() {
    cin >> n;
    adj.assign(n, {});
    rep(i,1,n-1){
        int x;
        cin >> x;
        --x;
        adj[x].pb(i);
        adj[i].pb(x);
    }
    cin >> s;
    auto ans = dfs();
    cout << min({ans[0],ans[1],ans[2]}) << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}