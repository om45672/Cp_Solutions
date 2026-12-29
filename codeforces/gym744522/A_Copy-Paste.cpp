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

// Main Function
void solve() {
    int n; cin>>n;
    int k; cin>>k;
    vi a(n); fr(i,n) cin>>a[i];
    vi suff(n,-1);
    suff.back() = a.back();
    for(int i=n-2;i>=0;--i) suff[i] = max(suff[i+1],a[i]);
    multiset<int> ms; ms.insert(a[0]);
    vi take;
    for(int i=1;i<n-1;++i){
        auto left = ms.upper_bound(a[i]);
        if(left==ms.begin() or suff[i+1]<a[i]){
            ms.insert(a[i]);
        } else {
            take.pb(a[i]);
            a[i] = *prev(left);
            ms.insert(a[i]);
        }
    }
    sort(rall(take));
    take.resize(k);
    print(accumulate(all(take),0LL));
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}
