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
int dp[2][(int)2e5+5];
int n;
vi a;
int f(bool prev_swapped = false,int idx=0){
    if(idx>=n) return 0;
    int& ans = dp[prev_swapped][idx];
    if(ans!=-1) return ans;
    // dont swap this one 
    if(!prev_swapped)
        ans = (idx?abs(a[idx]-a[idx-1]):0)+f(false,1+idx);
    else ans = abs(a[idx]-a[idx-2])+f(false,1+idx);
    // swap this one also
    if(idx+1<n){
        if(!prev_swapped)
            ans = min(ans,(idx?abs(a[idx+1]-a[idx-1]):0)+abs(a[idx]-a[idx+1])+f(true,2+idx));
        else ans = min(ans,abs(a[idx+1]-a[idx-2])+abs(a[idx]-a[idx+1])+f(true,2+idx));
    }
    return ans;
}
// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    for(auto& it: a) cin>>it;
    fr(i,2) fr(j,n+1) dp[i][j] = -1;
    print(f());
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}