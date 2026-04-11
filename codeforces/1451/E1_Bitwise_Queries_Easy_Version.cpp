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
inline int getXor(int i,int j){
    cout << "XOR " << i << " " << j << endl;
    int x;
    cin >> x;
    return x;
}
inline int getOr(int i,int j){
    cout << "OR " << i << " " << j << endl;
    int x;
    cin >> x;
    return x;
}
inline int getAnd(int i,int j){
    cout << "AND " << i << " " << j << endl;
    int x;
    cin >> x;
    return x;
}
// Main Function
void solve() {
    int n;
    cin >> n;
    int xa1a2 = getXor(1, 2);
    int xa2a3 = getXor(2, 3);
    int xa1a3 = xa2a3 ^ xa1a2;
    int Sa1a2 = xa1a2 + 2 * getAnd(1, 2);
    int Sa2a3 = xa2a3 + 2 * getAnd(2, 3);
    int Sa1a3 = xa1a3 + 2 * getAnd(1, 3);
    int a2 = (Sa1a2+Sa2a3-Sa1a3)/2;
    int a1 = Sa1a2 - a2;
    int a3 = Sa1a3 - a1;
    vi ans = {a1, a2, a3};
    rep(i, 4, n)
        ans.pb(getXor(1, i) ^ a1);
    cout << "! ";
    for(auto& it: ans)
        cout << it << " ";
    cout << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}