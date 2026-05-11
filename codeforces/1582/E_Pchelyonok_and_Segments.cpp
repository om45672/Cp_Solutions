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
const int N = 1e5 + 5, B = 450;
int a[N], dp[N][B], pref[N];

// Main Function
void solve() {
    int n;
    cin >> n;
    rep(i,1,n){
        cin >> a[i];
        pref[i] = pref[i - 1] + a[i];
    }
    int k = 0;
    while(k*(k+1)/2<=n)
        k++;
    fr(j,k)
        dp[n + 1][j] = -LINF;
    dp[n + 1][0] = LINF;
    per(i,n,1) fr(j,k){
        dp[i][j] = dp[i + 1][j];
        if(j and i+j-1<=n and pref[i+j-1]-pref[i-1]<dp[i+j][j-1]){
            dp[i][j] = max(dp[i][j], pref[i + j - 1] - pref[i - 1]);
        }
    }
    int ans = 0;
    fr(j, k) if (dp[1][j] > 0) ans = j;
    cout << ans << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}