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
int n;
vi a;
pii poss(int one, int two) {
    int three = 0;
    for (auto &it: a){
        int min_q = INF;
        rep(k1,0,one) rep(k2,0,two){
            int rem = it - k1 - 2 * k2;
            if(rem>=0 and rem%3==0){
                min_q = min(min_q, rem / 3);
            }
        }
        if(min_q==INF)
            return {false, -1};
        three = max(three,min_q);
    }
    return {true, three + one + two};
};
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    fr(i, n) cin >> a[i];
    sort(all(a));
    a.erase(unique(all(a)), end(a));
    n = sz(a);
    int ans = LINF;
    for (int one = 0; one < 3;++one)
        for (int two = 0; two < 3;++two){
            auto [flag, val] = poss(one, two);
            if(flag){
                ans = min(ans, val);
            }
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