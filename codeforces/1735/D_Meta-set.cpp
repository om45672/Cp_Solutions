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
inline int nc2(int n){
    return n * (n - 1) / 2;
}
// Main Function
void solve() {
    int n, k;
    cin >> n >> k;
    vector<vi> card(n, vi(k));
    fr(i, n) fr(j, k) cin >> card[i][j];
    map<vi, int> mpp;
    fr(i, n) mpp[card[i]] = i;
    vi cnt(n, 0);
    fr(i,n) rep(j,i+1,n-1){
        vi third;
        fr(a,k){
            if(card[i][a]==card[j][a])
                third.pb(card[i][a]);
            else
                third.pb(3 - card[i][a] - card[j][a]);
        }
        auto it = mpp.find(third);
        if(it!=mpp.end() and it->second>j){
            cnt[i]++, cnt[j]++, cnt[it->second]++;
        }
    }
    int ans = 0;
    for(auto& it: cnt)
        ans += nc2(it);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}