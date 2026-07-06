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
    vector<vector<int>> pref(n, vi(4, 0));
    fr(i,n){
        cin >> a[i];
        if(a[i]==1)
            pref[i][1] = 1;
        else if(a[i]==2)
            pref[i][2] = 1;
        else
            pref[i][3] = 1;
        if(i){
            rep(j, 1, 3) pref[i][j] += pref[i - 1][j];
        }
    }
    vi val(n), suff(n);
    fr(i,n){
        val[i] = i + 1 - 2 * pref[i][3];
    }
    suff[n-2] = val[n-2];
    per(i, n - 3, 0) suff[i] = max(suff[i + 1], val[i]);
    fr(i,n-2){
        if(2*pref[i][1]<(i+1))
            continue;
        if(suff[i+1]>=val[i])
            print("YES");
    }
    no;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}