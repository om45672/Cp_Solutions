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
    vi ns(4);
    fr(i, 4) cin >> ns[i];
    vector<vi> cs(4);
    fr(i,4){
        cs[i].resize(ns[i]);
        fr(j, ns[i]) cin >> cs[i][j];
    }
    vector<vector<vi>> bad(3);
    fr(i,3){
        bad[i].resize(ns[i + 1]);
        int m;
        cin >> m;
        fr(j,m){
            int x, y;
            cin >> x >> y;
            --x, --y;
            bad[i][y].pb(x);
        }
    }
    vector<vi> dp(4);
    dp[0] = cs[0];
    fr(i,3){
        dp[i + 1].resize(ns[i + 1]);
        multiset<int> s;
        fr(j, ns[i]) s.insert(dp[i][j]);
        fr(j,ns[i+1]){
            for(auto& k: bad[i][j])
                s.erase(s.find(dp[i][k]));
            if(s.empty())
                dp[i + 1][j] = LINF;
            else
                dp[i + 1][j] = *s.begin() + cs[i + 1][j];
            for(auto& k: bad[i][j])
                s.insert(dp[i][k]);
        }
    }
    int ans = *min_element(all(dp[3]));
    if(ans>=LINF)
        ans = -1;
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}