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
    int a = 0, b = 0;
    vi odd;
    fr(i,n){
        int s;
        cin >> s;
        vi curr(s);
        fr(j, s) cin >> curr[j];
        int mid = sz(curr) / 2;
        if(sz(curr)&1)
            odd.pb(curr[mid]);
        for (int j = 0; j < mid;++j)
            a += curr[j];
        for (int j = (sz(curr) & 1) ? mid + 1 : mid; j < sz(curr);++j)
            b += curr[j];
    }
    sort(all(odd));
    bool my = 1;
    while(sz(odd)){
        auto back = odd.back();
        odd.pop_back();
        if(my)
            a += back;
        else
            b += back;
        my ^= 1;
    }
    cout << a << " " << b << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}