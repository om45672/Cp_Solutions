#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
#define vf views::filter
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
int n,m;
vi a,w;
int dp[4782969];
int p3[15];
int f(int m1=0,int m2=0,int hash=0){
    int& ans = dp[hash];
    if(ans!=-1) return ans;
    int cnt = 0;
    fr(i,m){
        if((a[i]&m1)==m2) cnt++;
    }
    if(cnt<=1) return ans = 0;
    ans = INF;
    fr(i,n){
        if(!(m1&(1<<i))){
            int nm1 = m1|(1<<i);
            int cost = w[i]+max(f(nm1,m2,hash+p3[i]),f(nm1,m2|(1<<i),hash+2*p3[i]));
            ans = min(ans,cost);
        }
    }
    return ans;
}
// Main Function
void solve() {
    cin>>n>>m;
    a.resize(m),w.resize(n);
    fr(i,m){
        string s; cin>>s;
        int val =0;
        fr(j,n) if(s[j]=='1') val|=(1<<j);
        a[i] = val;
    }
    fr(i,n) cin>>w[i];
    p3[0] = 1;
    rep(i,1,n) p3[i] = p3[i-1]*3;
    memset(dp,-1,sizeof dp);
    print(f());
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}