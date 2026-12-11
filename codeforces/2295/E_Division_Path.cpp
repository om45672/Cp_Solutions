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
int n;
vector<pii> a;
// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    int maxx = -1, maxy = -1;
    for (auto& [x, y] : a){
        cin >> x >> y;
        maxx = max(maxx, x);
        maxy = max(maxy, y);
    }
    vector<vi> cnt(maxx + 1, vi(maxy+1, 0));
    for (auto& [x, y] : a) cnt[x][y]++;
    /*
        // direceted hai so brute dp?
    */
    vector<vi> dp(maxx + 1, vi(maxy + 1, 0));
    rep(x, 1, maxx) rep(y, 1, maxy) dp[x][y] =
        cnt[x][y] + max(dp[x - 1][y], dp[x][y - 1]);
    print(dp[maxx][maxy]);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}