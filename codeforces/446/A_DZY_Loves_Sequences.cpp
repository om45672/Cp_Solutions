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
    int n;
    cin >> n;
    vi a(n);
    fr(i, n) cin >> a[i];
    vi pref(n, 1), suff(n, 1);
    int prev = a[0];
    for(int i=1;i<n;++i){
        if(a[i]>prev)
            pref[i] = 1 + pref[i - 1];
        prev = a[i];
    }
    prev = a.back();
    for (int i = n - 2; i >= 0;--i){
        if(a[i]<prev)
            suff[i] = 1 + suff[i + 1];
        prev = a[i];
    }
    int curr_maxi = *max_element(all(pref));
    if(n>1){
        curr_maxi=max({curr_maxi,1+suff[1],1+pref[n-2]});
    }
    // debug(pref);
    // debug(suff);
    for (int i = 1; i < n - 1; ++i) {
        curr_maxi = max(curr_maxi, pref[i-1] + 1);
        curr_maxi = max(curr_maxi, suff[i+1] + 1);
        if(a[i+1] > a[i-1] + 1)
            curr_maxi = max(curr_maxi, pref[i - 1] + 1 + suff[i + 1]);
    }
    print(curr_maxi);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}