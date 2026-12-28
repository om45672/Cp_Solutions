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
    int n,q; cin>>n>>q;
    vi a(n); fr(i,n) cin>>a[i];
    set<pii> st; // {a[i], i}
    fr(i,n) st.insert({a[i], i});

    fr(i,q){
        int t; cin>>t;
        if(t&1){
            int p,v; cin>>p>>v;
            --p;
            st.erase({a[p], p});
            a[p] = v;
            st.insert({a[p], p});
        } else {
            int x; cin>>x;
            auto [mn, l] = *st.begin();
            auto [mx, r] = *st.rbegin();
            if(x < mn || x > mx){
                cout << -1 << '\n';
                continue;
            }
            if(mn == x){ cout << min(l, n - 2) + 1 << '\n'; continue; }
            if(mx == x){ cout << min(r, n - 2) + 1 << '\n'; continue; }
            while(abs(l - r) > 1){
                int mid = (l + r) / 2;
                if(a[mid] <= x) l = mid;
                else r = mid;
            }
            cout << min(l, r) + 1 << '\n';
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}
