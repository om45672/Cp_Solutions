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
int dp[50'005][4];
int n,x;
vi a;
int f(int idx=0,int mask=0){
    if(idx==n)
        return 0;
    int &ans = dp[idx][mask];
    if(ans!=-1)
        return ans;
    int smask = mask << 1;
    smask &= 2;
    ans = f(idx + 1, smask);
    if(!(mask&1))
        ans = max(ans,1+f(idx + 1, 1));
    if(mask==1){
        if((a[idx]+a[idx-1])>=(2*x))
            ans = max(ans, 1 + f(idx + 1, 3));
    }
    if(mask==3){
        if((a[idx]+a[idx-1]+a[idx-2])>=(3*x) and (a[idx]+a[idx-1])>=(2*x))
            ans = max(ans, 1 + f(idx + 1, 3));
    }
    return ans;
}
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    fr(i, n) cin >> a[i];
    cin >> x;
    fr(i, n) fr(j, 4) dp[i][j] = -1;
    print(f());
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}