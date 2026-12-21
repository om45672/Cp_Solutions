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
    map<string,pii> mpp;
    int n; cin>>n;
    vi maxi, mini;
    fr(i,n){
        string s; cin>>s;
        int b,w; cin>>b>>w;
        mini.pb(b-w);
        maxi.pb(b+w);
        mpp[s] = {b-w,b+w};
    }
    sort(all(maxi));
    sort(all(mini));
    for(auto& [s,pp]: mpp){
        auto [mn,mx] = pp;
        cout<<s<<" ";
        cout<<n+1-(upper_bound(all(mini),mx)-begin(mini))<<" ";
        cout<<n-(upper_bound(all(maxi),mn)-begin(maxi))+(mn==mx?1:0)<<'\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}