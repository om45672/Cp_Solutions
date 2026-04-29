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
vector<vi> grid;
vector<vector<pii>> dp, val;
pii get(int x){
    if(x==0)
        return {1, 1};
    int t = 0, f = 0;
    while(x%2==0){
        x /= 2;
        t++;
    }
    while(x%5==0){
        x /= 5;
        f++;
    }
    return {t, f};
}
pair<int,string> path(int num){
    vector<vi> dp(n, vi(n, LINF));
    fr(i,n) fr(j,n){
        int cost = (num == 0 ? val[i][j].ff : val[i][j].ss);
        if(i==0 and j==0)
            dp[i][j] = cost;
        else{
            if(i)
                dp[i][j] = min(dp[i][j], dp[i - 1][j] + cost);
            if(j)
                dp[i][j] = min(dp[i][j], dp[i][j - 1] + cost);
        }
    }
    string res = "";
    int i = n - 1, j = n - 1;
    while(i>0 or j>0){
        int cost = (num == 0 ? val[i][j].ff : val[i][j].ss);
        if(i>0 and dp[i][j]==dp[i-1][j]+cost){
            res += 'D';
            --i;
        } else{
            res += 'R';
            --j;
        }
    }
    reverse(all(res));
    return {dp[n - 1][n - 1], res};
}
// Main Function
void solve() {
    cin >> n;
    grid.assign(n, vi(n));
    val.assign(n, vector<pii>(n));
    int r0 = -1, c0 = -1;
    bool found = 0;
    fr(i,n) fr(j,n){
        cin >> grid[i][j];
        if(grid[i][j]==0){
            found = 1;
            r0 = i, c0 = j;
        }
        val[i][j] = get(grid[i][j]);
    }
    auto two = path(0),five=path(1);
    int ans = min(two.ff, five.ff);
    if(found and ans>1){
        cout << 1 << endl;
        fr(i, r0) cout << 'D';
        fr(i, c0) cout << 'R';
        fr(i, n - 1 - r0) cout << 'D';
        fr(i, n - 1 - c0) cout << 'R';
        cout << endl;
    } else{
        cout << ans << endl;
        cout << (two.ff < five.ff ? two.ss : five.ss) << endl;
    }
        
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}