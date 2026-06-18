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
    fr(i,n)
    cin >> a[i];
    vi b(n);
    fr(i, n) cin >> b[i];
    auto tempa = a, tempb = b;
    sort(all(tempa));
    sort(all(tempb));
    fr(i, n) if (tempa[i] > tempb[i]) print(-1);
    vi bad;
    fr(i, n) if (a[i] > b[i]) bad.pb(i);
    vi vis(n + 1, 0), arr;
    fr(i,n){
        int idx = -1;
        fr(j,n){
            if(vis[j])
                continue;
                if(a[j]<=b[i]){
                    if(idx==-1 or j<idx)
                        idx = j;
                }
        }
        if(idx==-1)
            print(-1);
        vis[idx] = 1;
        arr.pb(idx);
    }
    int ans = 0;
    fr(i, n) rep(j, i + 1, sz(arr) - 1) ans += arr[i] > arr[j];
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}