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
    int n,k,d;
    cin >> n >> k >> d;
    int curr = 1;
    bool poss = 0;
    fr(i,d){
        curr *= k;
        if(curr>=n){
            poss = 1;
            break;
        }
    }
    if(!poss)
        print(-1);
    vector<vi> ans(1004, vi(1004));
    rep(i,1,n-1){
        fr(j, d) ans[i][j] = ans[i - 1][j];
        per(j,d-1,0){
            ans[i][j] = (ans[i][j] + 1) % k;
            if(ans[i][j])
                break;
        }
    }
    fr(i, d) fr(j, n) cout << ans[j][i]+1 << " \n"[j == n - 1];
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}