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

// Main Function
void solve() {
    string a, b;
    cin >> a >> b;
    int n = sz(a), m = sz(b);
    vi prefa(n), prefb(m);
    prefa[0] = a[0] - '0', prefb[0] = b[0] - '0';
    rep(i, 1, n - 1) prefa[i] = (prefa[i-1] + a[i] - '0') % 10;
    rep(i, 1, m - 1) prefb[i] = (prefb[i - 1] + b[i] - '0') % 10;
    if(prefa.back()!=prefb.back())
        print(-1);
    vi dp(m + 1, 0);
    rep(i,1,n){
        int last = 0;
        rep(j,1,m){
            auto temp = dp[j];
            if(prefa[i-1]==prefb[j-1])
                dp[j] = 1 + last;
            else
                dp[j] = max(dp[j], dp[j - 1]);
            last = temp;
        }
    }
    print(dp.back());
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}