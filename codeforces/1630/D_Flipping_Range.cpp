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
pii get(vi& arr){
    int n = arr.size();
    vi dp(2, 0);
    dp[1] = -LINF;
    for (int i = n - 1; i >= 0;--i){
        vi ndp(2, -LINF);
        fr(p,2){
            ndp[p] = arr[i] + dp[p];
            ndp[p] = max(ndp[p], -arr[i] + dp[1 - p]);
        }
        dp.swap(ndp);
    }
    return {dp[0], dp[1]};
}
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    vi a(n);
    fr(i, n) cin >> a[i];
    int g = 0;
    fr(i, m){
        int x;
        cin >> x;
        g = gcd(g, x);
    }
    vector<vi> arr(g);
    fr(i, n) arr[i % g].pb(a[i]);
    int sum1 = 0, sum2 = 0;
    for(auto& vec: arr){
        auto [s1, s2] = get(vec);
        sum1 += s1;
        sum2 += s2;
    }
    print(max(sum1, sum2));
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}