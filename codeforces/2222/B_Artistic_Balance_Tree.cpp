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
    int n, m;
    cin >> n >> m;
    vi arr[2]; // odd, eve
    int sum = 0;
    fr(i,n){
        int x;
        cin >> x;
        sum += x;
        if(i&1)
            arr[1].pb(x);
        else
            arr[0].pb(x);
    }
    int one = 0, zero = 0;
    fr(i,m){
        int x;
        cin >> x;
        if(x&1)
            one++;
        else
            zero++;
    }
    sort(rall(arr[1]));
    sort(rall(arr[0]));
    int mark = 0;
    if(one and !arr[0].empty()){
        mark += arr[0][0];
        int lim = min(sz(arr[0]), one);
        rep(i, 1, lim - 1) if (arr[0][i] > 0) mark += arr[0][i];
    }
    if(zero and !arr[1].empty()){
        mark += arr[1][0];
        int lim = min(sz(arr[1]), zero);
        rep(i, 1, lim - 1) if (arr[1][i] > 0) mark += arr[1][i];
    }
    print(sum - mark);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}