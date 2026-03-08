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
    int n, h;
    cin >> n >> h;
    vi a(n+1);
    rep(i, 1, n) cin >> a[i];
    vector<vi> left(n + 3, vi(n + 3, 0)),right(n+3,vi(n+3,0));
    rep(i,1,n){
        int maxi = 0, sum = 0;
        per(j,i,1){
            maxi = max(maxi, a[j]);
            sum += maxi;
            left[j][i] = sum;
        }
        maxi = 0, sum = 0;
        rep(j,i,n){
            maxi = max(maxi, a[j]);
            sum += maxi;
            right[i][j] = sum;
        }
    }
    vi pref(n + 3, LINF), suff(n + 3, LINF);
    rep(i,1,n){
        rep(j, 1, i) pref[i] = min(pref[i], left[1][j] + right[j][i] - a[j]);
        rep(j, i, n) suff[i] = min(suff[i], left[i][j] + right[j][n] - a[j]);
    }
    int ans = pref[n];
    rep(i, 1, n - 1) ans = min(ans, pref[i] + suff[i + 1]);
    cout << (n * h - ans) << endl;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout.tie(0);
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}