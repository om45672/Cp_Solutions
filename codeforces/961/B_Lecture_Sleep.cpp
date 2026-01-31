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
const int MAXN = 1e5+23;
int dp[MAXN][2];
// Main Function
void solve() {
    int n,k; cin>>n>>k;
    vi a(n),t(n),pref;
    fr(i,n){
        cin>>a[i];
        if(pref.empty()) pref.pb(a[i]);
        else pref.pb(pref.back()+a[i]);
    }
    auto get = [&](int l,int r){
        int ans = pref[r];
        if(l) ans-=pref[l-1];
        return ans;
    };
    fr(i,n) cin>>t[i];
    memset(dp,0,sizeof dp);
    dp[n][1] = dp[n][0] = 0;
    per(i,n-1,0){
        dp[i][0] = (t[i]==1?a[i]:0)+dp[i+1][0];
        dp[i][1] = (t[i]==1?a[i]:0)+dp[i+1][1];
        if(i+k<=n) dp[i][0] = max(dp[i][0],get(i,i+k-1)+dp[i+k][1]);
    }
    cout<<max(dp[0][1],dp[0][0])<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}