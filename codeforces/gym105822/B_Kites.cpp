#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
// #include "debug.h"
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
const ll INF = (ll)4e18;
const ll LINF = (ll)4e18;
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
 
// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    map<int, int> mpp;
    int maxi = 0;
    int more = 0;
    fr(i, n){
        cin >> a[i];
        mpp[a[i]]++;
        maxi = max(maxi, mpp[a[i]]);
    }
    if(maxi>=4)
        print(0);
    for (auto &[x, y]: mpp)
        more += (y >= 2);
    if(more>=2)
        print(0);
    sort(all(a));
    if(more==1){
        int pos = -1;
        for(int i=1;i<n;i++){
            if(a[i]==a[i-1]){
                pos = i; 
                break;
            }
        }
 
        vi b;
        b.reserve(n-2);
        for(int i=0;i<n;i++){
            if(i==pos || i==pos-1) continue;
            b.push_back(a[i]);
        }
 
        ll mini = LINF;
        for(int i = 1; i < (int)b.size(); ++i){
            mini = min(mini, (ll)b[i] - (ll)b[i - 1]);
        }
        print(mini);
    }

    // No existing pairs -> find two disjoint adjacent pairs with minimal sum of differences
    if(n < 4){
        // should not happen per constraints, but safe-guard
        print(0);
    }
    int m = n - 1;
    vector<ll> d(m);
    for(int i = 0; i < m; ++i) d[i] = (ll)a[i+1] - (ll)a[i];

    // prefix min of d
    vector<ll> pref_min(m);
    pref_min[0] = d[0];
    for(int i = 1; i < m; ++i) pref_min[i] = min(pref_min[i-1], d[i]);

    ll ans = LINF;
    // choose second pair at index j, first pair must be at index <= j-2 (disjoint)
    for(int j = 2; j < m; ++j){
        ans = min(ans, d[j] + pref_min[j-2]);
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