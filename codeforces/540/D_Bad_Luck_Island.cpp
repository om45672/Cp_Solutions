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
array<double,3> dp[105][105][105];
array<double,3> f(int r,int s,int p){
    int zero = (r==0)+(s==0)+(p==0);
    if(zero==2){
        if(r) return {1.0,0.0,0.0};
        else if(s) return {0.0,1.0,0.0};
        return {0.0,0.0,1.0};
    }
    array<double,3>& ans = dp[r][s][p];
    if(ans[0]>-0.5 and ans[1]>-0.5 and ans[2]>-0.5) return ans;
    ans = {0.0,0.0,0.0}; // r,s,p
    auto F = [&](int a,int b)->double{
        return (1.0*a*b)/(1.0*r*s + 1.0*r*p + 1.0*s*p);
    };
    if(r and s){
        auto temp = f(r,s-1,p);
        fr(i,3){
            ans[i]+=F(r,s)*temp[i];
        }
    } 
    if(r and p){
        auto temp = f(r-1,s,p);
        fr(i,3){
            ans[i]+=F(r,p)*temp[i];
        }
    }
    if(s and p){
        auto temp = f(r,s,p-1);
        fr(i,3){
            ans[i]+=F(s,p)*temp[i];
        }
    }
    return ans;
}
// Main Function
void solve() {
    int r,s,p;
    cin>>r>>s>>p;
    fr(i,102) fr(j,102) fr(k,102) dp[i][j][k] = {-1.0,-1.0,-1.0};
    auto ans = f(r,s,p);
    cout<<fixed<<setprecision(12)<<ans[0]<<" "<<ans[1]<<" "<<ans[2]<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}