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
    int s,q; cin>>s>>q;
    vi d;
    for(int i=1;i*i<=s;++i){
        if(s%i==0){
            d.pb(i);
            if(i*i!=s) d.pb(s/i);
        }
    }
    sort(all(d));
    int k = sz(d);
    vi pref(k);
    int prev = 0;
    fr(i,k){
        int curr = d[i];
        int len =  curr-prev;
        int h = s/curr;
        int add = len*h;
        pref[i] = add+(i?pref[i-1]:0);
        prev = curr;
    }
    auto F = [&](int x)->int{
        auto it =lower_bound(all(d),x);
        int idx = it-begin(d);
        if(it!=end(d) and *it==x) return pref[idx];
        int bfr = (idx?pref[idx-1]:0);
        int pdiv = (idx?d[idx-1]:0);
        int h = s/d[idx];
        return bfr+(x-pdiv)*h;
    };
    fr(i,q){
        int x,y; cin>>x>>y;
        int lim = s/y;
        int t = upper_bound(all(d),lim)-begin(d)-1;
        int ans = 0;
        if(x<=d[t]) ans = x*y;
        else ans = d[t]*y+F(x)-pref[t];
        cout<<ans<<'\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}