#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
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
    int n,k; cin>>n>>k;
    vi occ(k+1,-1);
    vi a(n);
    int mx = 0;
    fr(i, n) {
        cin >> a[i];
        while (mx < a[i]) {
            mx++;
            occ[mx] = i; // first idx with a[i]>=mx
        }
    }
    occ[0] = 0;
    vector dp(k+1,vi(k+1,-1));
    dp[0][0] = 0;
    int ans = 0;
    rep(curr_k,1,mx) rep(lastk,0,curr_k-1){
        if(lastk and occ[lastk]==occ[curr_k]) continue;
        rep(total,lastk+curr_k,k){
            if(dp[lastk][total-curr_k]==-1) continue;
            int val = dp[lastk][total-curr_k]+(occ[curr_k]-occ[lastk])*lastk;
            dp[curr_k][total] = max(dp[curr_k][total],val);
            ans = max(ans,dp[curr_k][total]+(n-occ[curr_k])*curr_k);
        }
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
