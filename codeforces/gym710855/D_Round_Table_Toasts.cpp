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
#define vf views::filter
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
vi h;
int dp[605][605];
int get(int l,int r){
    if(dp[l][r]!=-1) return dp[l][r];
    if(l==r){
        return LINF;
    }
    if(l>r) return 0;
    int ans = LINF;
    rep(i,l+1,r){
            int p1 = get(l+1,i-1),p2 = get(i+1,r);
            if(p1<LINF and p2<LINF) ans = min(ans,abs(h[l]-h[i])+p1+p2);
    }
    return dp[l][r] = ans;
}
// Main Function
void solve() {
    memset(dp,-1,sizeof dp);
    cin>>n;
    h.resize(2*n);
    fr(i,2*n) cin>>h[i];
    int ans = get(0,2*n-1);
    if(ans>=LINF) ans = -1;
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}