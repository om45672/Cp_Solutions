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
int n, d;
vi a;
int get(vi& pref,int i,int x){
    int l = i - x, r = i + x;
    auto sum = [&](int l, int r) -> int {
        int ans = pref[r];
        if(l)
            ans -= pref[l - 1];
        return ans;
    };
    if(l>=0 and r<n)
        return sum(l, r);
    if(l<0)
        return sum(0, r) + sum(n + l, n - 1);
    return sum(l, n - 1) + sum(0, r % n);
}
// Main Function
void solve() {
    cin >> n >> d;
    a.resize(n);
    fr(i, n) cin >> a[i];
    vi pref(n, 0);
    pref[0] = a[0];
    for (int i = 1; i < n;++i)
        pref[i] += pref[i - 1]+a[i];
    int ans = 0;
    fr(i,n){
        int total = get(pref, i, d) - a[i];
        int add = 2 * d * a[i] - total;
        ans += max(add, 0LL);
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