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
inline int add(int x,int y){
    return (x + y) % MOD;
}
inline int mul(int x,int y){
    return (x * y) % MOD;
}
int n,h;
vi a;

// Main Function
void solve() {
    cin >> n >> h;
    a.resize(n);
    fr(i, n) cin >> a[i];
    vi ways(2005, 0);
    ways[0] = 1;
    fr(i,n){
        int req = h - a[i];
        if(req<0 or req>2000)
            print(0);
        vi nways(2005, 0);
        int ff = ways[req];
        int ss = (req > 0) ? ways[req - 1] : 0;
        nways[req] = add(ff, ss);
        if(req>0){
            nways[req - 1] = add(mul(ff, req), mul(ss, req));
        }
        ways.swap(nways);
    }
    print(ways[0]);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}