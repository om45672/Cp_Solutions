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
// bracket interval dp trick...
int dp[205][205][1005]; // idx , open , imbal
vi a;
int n, k;
inline void add(int& x,int y){
    x += y;
    if(x>=MOD)
        x -= MOD;
}
// Main Function
void solve() {
    cin >> n >> k;
    a.resize(n);
    fr(i, n) cin >> a[i];
    sort(all(a));
    memset(dp, 0, sizeof dp);
    dp[0][0][0] = 1;
    fr(i,n){
        int d = (i == 0 ? 0 : a[i] - a[i - 1]);
        fr(g,i+1) fr(c,k+1){
            int ways = dp[i][g][c];
            if(!ways)
                continue;
            int nc = c + g * d;
            if(nc>k)
                continue;
            add(dp[i + 1][g][nc], ways); // single
            if(g<n)
                add(dp[i + 1][g + 1][nc], ways); // open
            if(g){
                add(dp[i + 1][g][nc], int(1LL*ways * g % MOD)); // add
                add(dp[i + 1][g - 1][nc], int(1LL*ways * g % MOD)); // close
            }
        }
    }
    int ans = 0;
    fr(i, k + 1) add(ans, dp[n][0][i]);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}