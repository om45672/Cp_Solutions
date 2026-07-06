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
bool valid(int k,int curr_len,int unik,int min_freq){
    // debug(k, curr_len, unik, min_freq);
    if(k==curr_len)
        return 1;
    if(k>curr_len){
        if((k-curr_len)%unik==0)
            return 1;
        return 0;
    }
    int diff = curr_len - k;
    if(diff%unik!=0)
        return 0;
    int last = curr_len - (unik * min_freq);
    // debug(last);
    if(k>last)
        return 1;
    return 0;
}
// Main Function
void solve() {
    int n, k;
    cin >> n >> k;
    vi a(n);
    map<int, int> mpp;
    fr(i, n) cin >> a[i], mpp[a[i]]++;
    int unik = sz(mpp);
    vector<vi> arr(n+1);
    for(auto& [val,f]: mpp)
        arr[f].pb(val);
    int ans = 0;
    int curr_len = n;
    rep(i,1,n){
        if(arr[i].empty()) continue;
        if(valid(k,curr_len,unik,i))
            ans++;
        unik -= sz(arr[i]);
        curr_len -= i * sz(arr[i]);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}