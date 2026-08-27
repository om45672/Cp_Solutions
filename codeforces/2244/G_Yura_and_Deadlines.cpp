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
    int n;
    cin >> n;
    vi a(n+1);
    rep(i,1,n) cin>>a[i];
    vi dp(n + 1, 0);
    vi bit(n + 1, 0);
    vector<vi> curr(n + 2);
    auto update = [&](int idx, int val)->void{
        for(;idx<=n;idx+=idx&-idx){
            bit[idx] = max(bit[idx], val);
        }
    };
    auto query = [&](int idx){
        int mx = 0;
        for (; idx > 0;idx-=idx&-idx){
            mx = max(mx, bit[idx]);
        }
        return mx;
    };
    int ans = 0;
    for (int i = 1; i <= n;++i){
        for(auto& it: curr[i]){
            update(it, dp[it]);
        }
        if(a[i]>=n)
            dp[i] = a[i];
        else{
            int mx = 0;
            int maxj = i - a[i] - 1;
            if(maxj>=1)
                mx = query(maxj);
            dp[i] = a[i] + mx;
            int time = i + a[i] + 1;
            if(time<=n) curr[time].pb(i);
        }
        ans = max(ans,dp[i]);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}