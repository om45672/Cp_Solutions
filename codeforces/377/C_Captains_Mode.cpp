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
void solve(){
    int n;
    cin >> n;
    vi s(n);
    fr(i, n) cin >> s[i];
    sort(rall(s));
    int m;
    cin >> m;
    vector<pair<char, int>> arr(m);
    fr(i, m) cin >> arr[i].ff >> arr[i].ss;
    vi dp(1 << m, 0);
    per(i,m-1,0){
        vi ndp = dp;
        for (int mask = 0; mask < (1 << m);++mask){
            if(__builtin_popcount(mask)>i)
                continue;
            if(arr[i].ff=='p'){
                int best = (arr[i].ss == 1) ? -INF : INF;
                fr(j,m){
                    if(!(mask&(1<<j))){
                        if(arr[i].ss==1)
                            best = max(best, s[j] + dp[mask | (1 << j)]);
                        else
                            best = min(best, -s[j] + dp[mask | (1 << j)]);
                    }
                }
                ndp[mask] = best;
            } else{
                int best = dp[mask];
                fr(j,m){
                    if(!(mask&(1<<j))){
                        if(arr[i].ss==1)
                            best = max(best, dp[mask | (1 << j)]);
                        else
                            best = min(best, dp[mask | (1 << j)]);
                    }
                }
                ndp[mask] = best;
            }
        }
        dp.swap(ndp);
    }
    print(dp[0]);
}
    
signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}