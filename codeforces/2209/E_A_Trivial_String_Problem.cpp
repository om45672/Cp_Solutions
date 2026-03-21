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
#define print(x) do{ cout << x << endl; return; } while(0)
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
int LPS(const string& s){
    int n = s.size();
    vi lps(n, 0),dp(n,0);
    dp[0] = 1;
    int ans = 1;
    rep(i,1,n-1){
        int j = lps[i - 1];
        while(j and s[i]!=s[j])
            j = lps[j - 1];
        if(s[i]==s[j])
            j++;
        lps[i] = j;
        dp[i] = 1;
        if(j)
        dp[i] = max(dp[i], dp[i - j] + dp[j - 1]);
        ans += dp[i];
    }
    return ans;
}

// Main Function
void solve() {
    int n, q;
    cin >> n >> q;
    string s;
    cin >> s;
    while(q--){
        int l, r;
        cin >> l >> r;
        --l, --r;
        string curr = "";
        rep(i, l, r) curr += s[i];
        cout << LPS(curr) << endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}