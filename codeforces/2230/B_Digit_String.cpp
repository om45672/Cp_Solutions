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
string s;
int dp[(int)3e5 + 5][5];

int f(int idx, int last) {
    if(idx == n)
        return 0;
    int &ans = dp[idx][last];
    if(ans != -1)
        return ans;
    ans = 1 + f(idx + 1, last);
    int d = s[idx] - '0';

    bool bad = d == 4;
    if(last) {
        int x = last * 10 + d;
        if(x % 4 == 0) bad = true;
    }
    if(!bad) {
        ans = min(ans, f(idx + 1, d));
    }
    return ans;
}

// Main Function
void solve() {
    cin >> s;
    n = sz(s);
    fr(i, n + 1)
        fr(j, 5)
            dp[i][j] = -1;

    print(f(0, 0));
}


signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}