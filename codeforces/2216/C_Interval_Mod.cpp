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
    int n, k, p, q;
    cin >> n >> k >> p >> q;
    /*
    1. ai%p
    2. ai%q%p
    */
    vi first, second,opt;
    fr(i,n){
        int x;
        cin >> x;
        int f = x % p;
        int s = (x%q)%p;
        ff.pb(f);
        ss.pb(s);
        opt.pb(min(f, s));
    }
    int optsum = 0, fsum = 0, ssum = 0;
    fr(i,k){
        optsum += opt[i];
        fsum += ff[i];
        ssum += ss[i];
    }
    int mini = min(fsum - optsum, ssum - optsum);
    for (int r = k, l = 0; r < n;++r,++l){
        optsum += opt[r] - opt[l];
        fsum += ff[r] - ff[l];
        ssum += ss[r] - ss[l];
        mini = min({mini,fsum - optsum, ssum - optsum});
    }
    print(accumulate(all(opt), 0LL) + mini);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}