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
template <class T>
inline void ckmin(T &a, const T &b) {
    if (b < a) a = b;
}
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n),b(n);
    for(auto& it: a) cin>>it;
    for(auto& it: b) cin>>it;
    vi cost(16,LINF);
    fr(i,n){
        ckmin(cost[1],abs(a[0]-b[i]));
        ckmin(cost[2],abs(a[n-1]-b[i]));
        ckmin(cost[4],abs(b[0]-a[i]));
        ckmin(cost[8],abs(b[n-1]-a[i]));
    }
    cost[5] = abs(a[0]-b[0]);
    cost[9] = abs(a[0]-b[n-1]);
    cost[6] = abs(a[n-1]-b[0]);
    cost[10] = abs(a[n-1]-b[n-1]);
    vi ans(16,LINF);
    ans[0] = 0;
    fr(i,16) fr(j,16) ckmin(ans[i|j],ans[i]+cost[j]);
    print(ans.back());
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}