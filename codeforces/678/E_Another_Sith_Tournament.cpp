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
int n;
vector<vector<double>> p;
double dp[1<<18];
double f(int mask =0){
    if(__builtin_popcountll(mask)==n-1){
        if(mask&1) return 0.0;
        return 1.0;
    }
    double& ans = dp[mask];
    if(ans>-0.5) return ans;
    ans = 0.0;
    fr(i,n){
        if((mask>>i)&1) continue;
        fr(j,n){
            if(i==j) continue;
            if((mask>>j)&1) continue;
            double curr = p[i][j]*f(mask|(1<<j))
            +p[j][i]*f(mask|(1<<i));
            ans = max(ans,curr);
        }
    }
    return ans;
}
// Main Function
void solve() {
    cin>>n;
    p.assign(n,vector<double>(n,0.0));
    fr(i,n) fr(j,n) cin>>p[i][j];
    cout<<fixed<<setprecision(15);
    if(n==1){
        cout<<1.<<'\n';
        return ;
    }
    fr(i,1<<18) dp[i]  = -1.0;
    double ans =f();
    cout<<ans<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}