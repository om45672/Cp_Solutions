#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
// #define int long long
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
/*
    <=> states -> idx, matter-antimatter
    <=> if the second state is ever zero we can split 
    <=> skip eitherways
*/
inline int add(int x,int y){
    return (x + y) % MOD;
}
const int off = 10'000;
int dp[2][1001][20'001];
int n;
vi a;
int f(bool started = 0, int idx = 0, int diff = 0){
    if(idx==n)
        return started and diff == 0;
    int &ans = dp[started][idx][diff+off];
    if(ans!=-1)
        return ans;
    ans = 0;
    if(!started){
        ans = add(ans, f(0, idx + 1, 0));
    } else{
        ans = diff == 0;
    }
    ans = add(ans, f(1, idx + 1, diff + a[idx]));
    ans = add(ans, f(1, idx + 1, diff - a[idx]));
    return ans;
}
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    fr(i, n) cin >> a[i];
    memset(dp, -1, sizeof dp);
    cout << f() << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}