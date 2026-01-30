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
int n;
vi a;
int dp[101][2];
// int f(int idx=0,int done=0){
//     if(idx==n) return done?0:-LINF;
//     int& ans = dp[idx][done];
//     if(ans!=-1) return ans;
//     ans = a[idx]+f(idx+1,done); // skip
//     if(done) return ans;
//     int zero = 0;
//     for(int j=idx;j<n;++j){
//         zero+=(a[j]==0);
//         ans = max(ans,zero+f(j+1,1));
//     }
//     return ans;
// }
// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    fr(i,n) cin>>a[i];
    dp[n][1] =0,dp[n][0]=-LINF;
    for(int i=n-1;i>=0;--i){
        dp[i][1] = a[i]+dp[i+1][1];
        dp[i][0] = a[i]+dp[i+1][0];
        int zero=0;
        for(int j=i;j<n;++j){
            zero+=a[j]==0;
            dp[i][0] = max(dp[i][0],zero+dp[j+1][1]);
        }
    }
    cout<<dp[0][0]<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}