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
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
int n,k,m; 
int dp[1001][101][2];
int power[1001];
inline int add(int x,int y,int mod){
    return (x+y)%mod;
}
inline int mul(int x,int y,int mod){
    return x*y%mod;
}
int f(int idx=0,int curr_mod=0,bool pref=0){
    if(idx==n) return pref;
    int& ans = dp[idx][curr_mod][pref];
    if(ans!=-1) return ans;
    ans = 0;
    fr(i,10){
        if(idx==n-1 and i==0) continue;
        int new_mod = add(curr_mod,mul(i,power[idx],k),k);
        int new_pref = pref|((new_mod==0) and (i));
        ans = add(ans,f(idx+1,new_mod,new_pref),m);
    }
    return ans;
}
// Main Function
void solve() {
    memset(dp,-1,sizeof dp);
    cin>>n>>k>>m;
    power[0] = 1%k;
    rep(i,1,n) power[i] = mul(power[i-1],10,k);
    print(f());
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}