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
inline int nc2(int x){
    return x * (x + 1) / 2;
}
// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n), b(n);
    vi one;
    fr(i, n){
        cin >> a[i];
        if(a[i]==1)
            one.pb(i);
    }
    fr(i, n){
        cin >> b[i];
        if(b[i]==1)
            one.pb(i);
    }
    if(one.empty()){
        print(nc2(n));
    }
    sort(all(one));
    int ans = 0;
    for (int i = 0; i < sz(one);++i){
        int len = one[i];
        if(i)
            len = max(0LL, one[i] - one[i - 1] - 1);
        ans += nc2(len);
    }
    ans += nc2(n - one.back()-1);
    // debug(ans);
    one.erase(unique(all(one)), end(one));
    vi dp(n, n);
    vi aa(n + 2, LINF), bb(n + 2, LINF);
    per(i,n-1,0){
        if(a[i]==b[i]){
            int nxt = a[i] + 1;
            int idxa = aa[nxt];
            int idxb = bb[nxt];
            int mini = min(idxa, idxb);
            if(mini==LINF)
                dp[i] = n;
            else if(idxa==idxb)
                dp[i] = dp[mini];
            else
                dp[i] = mini;
        }
        aa[a[i]] = i;
        bb[b[i]] = i;
    }
    fr(idx,sz(one)){
        int i = one[idx];
        if(a[i]==1 and b[i]==1){
            int prev = (idx == 0) ? -1 : one[idx - 1];
            int left = i - prev;
            int j = dp[i];
            ans += left * (j - i);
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