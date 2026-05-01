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
const int N = 3e5 + 3;
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vector<vector<pii>> arr(N);
    fr(i,m){
        int u, v, w;
        cin >> u >> v >> w;
        arr[w].pb({u, v});
    }
    vi dp(N, 0), tmp(N, 0);
    fr(i,N){
        fr(j, sz(arr[i])){
            auto& [u, v] = arr[i][j];
            tmp[v] = 0;
        }
        fr(j,sz(arr[i])){
            auto& [u, v] = arr[i][j];
            tmp[v] = max(tmp[v], dp[u] + 1);
        }
        fr(j,sz(arr[i])){
            auto &[u, v] = arr[i][j];
            dp[v] = max(dp[v], tmp[v]);
        }
    }
    print(*max_element(all(dp)));
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}