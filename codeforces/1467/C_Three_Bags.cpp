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
vector<vi> a(3, vi());
vi n(3, 0);
int get(){
    int ans = 0;
    int m1 = a[1][0], m2 = a[2][0];
    int s1 = 0, s2 = 0;
    for(auto& it: a[0])
        ans += it;
    rep(i, 1, n[1] - 1) s1 += a[1][i];
    rep(i, 1, n[2] - 1) s2 += a[2][i];
    return ans+max({s2 - m1 + s1 - m2, m2 + s2 - m1 - s1, m1 + s1 - m2 - s2});
}
// Main Function
void solve() {
    cin >> n[0] >> n[1] >> n[2];
    a[0].resize(n[0]);
    a[1].resize(n[1]);
    a[2].resize(n[2]);
    fr(i,3){
        fr(j,n[i]){
            cin >> a[i][j];
        }
        sort(all(a[i]));
    }
    int ans = get();
    swap(a[0], a[1]);
    swap(n[0], n[1]);
    ans = max(ans, get());
    swap(a[0], a[2]);
    swap(n[0], n[2]);
    ans = max(ans, get());
    cout << ans << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}