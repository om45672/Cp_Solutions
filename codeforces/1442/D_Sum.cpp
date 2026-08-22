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
int n,k; 
vector<vi> pref;
vi sum,dp,len;
int ans = 0;
void f(int l,int r){
    if(l==r){
        int i = l;
        for(int x=0;x<=len[i] and x<=k;++x){
            if(dp[k-x]==-LINF) continue;
            ans = max(ans,dp[k-x]+pref[i][x]);
        }
        return ;
    }
    int mid = (l+r)>>1;
    auto temp = dp;
    rep(i,l,mid){
        int w = len[i],val=sum[i];
        for(int x=k;x>=w;--x){
            if(dp[x-w]!=-LINF) dp[x] = max(dp[x],dp[x-w]+val);
        }
    }
    f(mid+1,r);
    dp = temp;
    for(int i=mid+1;i<=r;++i){
        int w = len[i],val = sum[i];
        for(int x=k;x>=w;--x){
            if(dp[x-w]!=-LINF) dp[x] = max(dp[x],dp[x-w]+val);
        }
    }
    f(l,mid);
    dp = temp;
}
// Main Function
void solve() {
   cin>>n>>k;
   pref.resize(n);
   sum.resize(n);
   len.resize(n);
   fr(i,n){
    int m; cin>>m;
    len[i] = min(m,k);
    pref[i].resize(len[i]+1);
    pref[i][0] = 0;
    rep(j,1,m){
        int x; cin>>x;
        if(j<=k) pref[i][j] = pref[i][j-1]+x;
    }
    sum[i] = pref[i][len[i]];
   }
   dp.assign(k+1,-LINF);
   dp[0] = 0;
   f(0,n-1);
   cout<<ans<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}