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
const int N = 3e5 + 5;
int n, x;
vi a;
int dp[N][2][2][2][2];
int f(int idx=0,int s=0,int e=0,int mul=0,int emul=0){
    if(idx==n)
        return 0;
    int &ans = dp[idx][s][e][mul][emul];
    if(ans!=-1) return ans;
    if(e)
        return 0;
    ans = 0;
    if(s==0){ // start a subarray
        ans = max(ans, f(idx + 1, 0, 0, 0, 0));   
        ans = max(ans,a[idx]+f(idx + 1, 1, 0, 0, 0)); // not multiplied
        ans = max(ans, (a[idx]*x)+f(idx + 1, 1, 0, 1, 0)); // multiplied
    }else if(s==1){ // already under a subarray
        if(mul==1 and emul==0){ // can end multiplication or can extend
            ans = max(ans, (a[idx] * x) + f(idx + 1, 1, 0, 1, 0)); // extend
            ans = max(ans, (a[idx] * x) + f(idx + 1, 1, 1, 1, 0)); // extend
            ans = max(ans, a[idx] + f(idx + 1, 1, 0, 0, 1));
            ans = max(ans, a[idx] + f(idx + 1, 1, 1, 0, 1));
        } else if(mul==0 and emul==0){ // multiplication is not started yet
            ans = max(ans, a[idx] + f(idx+1, 1, 0, 0, 0)); // not start
            ans = max(ans, a[idx] + f(idx+1, 1, 1, 0, 0)); // not start
            ans = max(ans, (a[idx] * x) + f(idx + 1, 1, 0, 1, 0));
            ans = max(ans, (a[idx] * x) + f(idx + 1, 1, 1, 1, 0));
        } else if(mul==0 and emul==1){ // multiplication is done but subarray is still running
            ans = max(ans, a[idx] + f(idx + 1, 1, 0, 0, 1)); // extend
            ans = max(ans, a[idx] + f(idx + 1, 1, 1, 0, 1)); // end it
        }
    }
    return ans;
}
// Main Function
void solve() {
    cin >> n >> x;
    a.resize(n);
    fr(i, n) cin >> a[i];
    memset(dp, -1, sizeof dp);
    print(f());
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}