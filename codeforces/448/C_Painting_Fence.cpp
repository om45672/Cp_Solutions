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
// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    for(auto& it: a) cin>>it;
    vi ndp(n+1,0),dp(n+1);
    for(int i=n-1;i>=0;--i){
        for(int hori=0;hori<=n;++hori){
            int nh = hori;
            if(nh>a[i]) nh = a[i];
            if(nh==a[i]) dp[hori] = ndp[nh];
            else{
                dp[hori] =1+ndp[nh];
                if(a[i]<=n) dp[hori] = min(dp[hori],a[i]-nh+ndp[a[i]]);
            }
        }
        ndp.swap(dp);
    }
    cout<<ndp[0]<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}