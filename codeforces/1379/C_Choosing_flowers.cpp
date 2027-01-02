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
int n,m;
vi a,b;
// Main Function
void solve() {
    cin>>n>>m;
    a.resize(m);
    b.resize(m);
    fr(i,m) cin>>a[i]>>b[i];
    auto sorted_a = a; sort(rall(sorted_a));
    vi pref(m+1,0);
    fr(i,m) pref[i+1] = pref[i]+sorted_a[i];
    int ans = 0;
    fr(i,m){
        int cnt = lower_bound(all(sorted_a),b[i],greater<>())-begin(sorted_a);
        if(cnt>=n){
            ans = max(ans,pref[n]);
            continue;
        }
        int curr  = pref[cnt];
        int rem = n-cnt;
        if(a[i]>b[i]){
            curr+=rem*b[i];
        } else {
            curr+=a[i]+(rem-1)*b[i];
        }
        ans = max(ans,curr);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}
