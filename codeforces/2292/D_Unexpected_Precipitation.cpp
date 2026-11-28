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
vi x, y;
vector <vi> dp;

int f(int idx = 0, int plus = 1) {
    if (idx == n) return 0;
    int& ans = dp[idx][plus];
    if (ans != -LINF) return ans;
    ans = f(idx + 1, 1 - plus);
    if (plus) ans = max(ans, x[idx] - y[idx] + f(idx + 1, plus));
    else ans = min(ans, y[idx] - x[idx] + f(idx + 1, plus));
    return ans;
}

// Main Function
void solve() {
    cin>>n;
    x.resize(n), y.resize(n);
    for (auto& it : x) cin >> it;
    for (auto& it : y) cin >> it;

    dp.assign(n, vi(2,-LINF));
    int ans = f();
    if (ans == 0) print("Draw");
    else if(ans>0)
        print("Sunny");
    else
        print("Aubrey");
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}