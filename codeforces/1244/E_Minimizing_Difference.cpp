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
int n,k;
vi a;
int mini, maxi;
int chk1(int high,int gap){
    int low = high-gap;
    int cnt = 0;
    for(auto& it: a){
        if (it < low) cnt += low - it;
        if (it > high) cnt += it - high;
    }
    return cnt;
}
bool chk(int mid) {
    int low = mini,high=maxi;
    while(low<=high){
        int m1 = (low + high) >> 1;
        if (chk1(m1,mid) < chk1(m1 + 1,mid)) high = m1 - 1;
        else low = m1 + 1;
    }
    return chk1(low,mid) <= k;
}
// Main Function
void solve() {
    cin >> n >> k;
    a.resize(n);
    fr(i, n) cin >> a[i];
    int low = 0, high = INF;
    mini = ranges::min(a), maxi = ranges::max(a);
    while (low <= high) {
        int mid = (low + high) >> 1;
        if (chk(mid)) high = mid - 1;
        else low = mid + 1;
    }
    print(low);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}