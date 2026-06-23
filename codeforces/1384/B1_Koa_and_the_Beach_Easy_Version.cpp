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
#define yes cout << "Yes\n"
#define no cout << "No\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
int n, k, l;
vi a;
vi p;
int depth(int idx,int time){
    if(idx==0)
        return 0;
    return a[idx] + p[time% (2 * k)];
}
int dp[105][205];
int f(int idx=0,int t=0){
    if(idx>n)
        return 1;
    t %= (2*k);
    if(depth(idx,t)>l)
        return 0;
    int &ans = dp[idx][t];
    if(ans!=-1)
        return ans;
    ans = 0;
    int stay_time = 0;
    while(stay_time<2*k){
        int curr_depth = depth(idx, t + stay_time);
        if(curr_depth<=l){
            if(f(1+idx,(t+stay_time+1)%(2*k)))
                return ans = 1;
        } else
            break;
        stay_time++;
    }
    return ans;
}
// Main Function
void solve() {
    cin >> n >> k >> l;
    a.resize(n + 1);
    rep(i, 1, n) cin >> a[i];
    fr(i, n + 1) fr(j, 2 * k + 1) dp[i][j] = -1;
    int val = 0;
    p.clear();
    fr(i, k + 1) p.pb(val++);
    val-=2; // tf
    while(val>=1)
        p.pb(val--);
    f() ? yes : no;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}