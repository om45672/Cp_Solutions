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
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define mp make_pair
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
    int n;
    cin >> n;
    vector<pii> vec(n);
    for(auto& [x,y]: vec) cin >> x >> y;
    ld ans = 0;
    vector<ld> p2(70);
    p2[0] = 1.0;
    rep(i, 1, 65) p2[i] = p2[i-1] * 0.5;
    bool small_n = (n <= 60);
    ld prob_denom = 1.0; 
    if(small_n) {
        int total_subsets = (1LL << n);
        int invalid = 1 + n + n * (n - 1) / 2;
        prob_denom = (ld)(total_subsets - invalid);
    }
    fr(i,n){
        int limit = min(n - 2, 60LL);
        rep(len, 1, limit){
            int j = (i + len) % n;
            int cp = vec[i].ff * vec[j].ss - vec[j].ff * vec[i].ss;
            int dx = abs(vec[i].ff - vec[j].ff);
            int dy = abs(vec[i].ss - vec[j].ss);
            int b = std::gcd(dx, dy);
            ld term = 0.5 * (ld)cp - 0.5 * (ld)b;
            ld prob = 0;
            if(small_n) {
                int M = n - len - 1;
                int ways = (1LL << M) - 1;
                prob = (ld)ways / prob_denom;
            } else {
                prob = p2[len + 1];
            }
            ans += term * prob;
        }
    }
    ans += 1.0;
    cout << fixed << setprecision(10) << ans << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}