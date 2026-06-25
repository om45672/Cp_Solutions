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

// Main Function
void solve() {
    int n,m;
    cin >> n >> m;
    vi dp(n + 2, 0), pref(n + 2, 0), sweep(n + 2, 0);
    dp[1] = pref[1] = 1;
    int curr = 0;
    rep(i,1,n){
        curr = (curr + sweep[i]) % m;
        if(i>1){
            dp[i] = (pref[i-1]+curr) % m;
            pref[i] = (dp[i] + pref[i - 1]) % m;
        }
        int val = dp[i];
        for (int z = 2; i * z <= n;++z){
            int l = i * z;
            int r = min(n, (i + 1) * z - 1);
            sweep[l] = (sweep[l] + val) % m;
            sweep[r + 1] = (sweep[r + 1] - val + m) % m;
        }
    }
    cout << dp[n] << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}