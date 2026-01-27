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
const int N = 2e5+10;
int lazy[N]; 

// Main Function
void solve() {
    int n; cin >> n;
    vi arr;
    arr.pb(0);
    int Tsum = 0;
    fr(i, n) {
        int t; cin >> t;
        if (t == 1) {
            int a, x; cin >> a >> x;
            if (a > 0) lazy[a - 1] += x; 
            Tsum += a * x;
        }
        else if (t == 2) {
            int k; cin >> k;
            arr.pb(k);
            lazy[sz(arr) - 1] = 0; 
            Tsum += k;
        }
        else {
            int idx = sz(arr) - 1;
            int val = arr.back() + lazy[idx];
            Tsum -= val;
            if (idx > 0) lazy[idx - 1] += lazy[idx];
            
            arr.pop_back();
        }
        cout << fixed << setprecision(6) << (ld)Tsum / sz(arr) << endl;
    }
}


signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}