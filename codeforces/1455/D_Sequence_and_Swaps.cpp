#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
// #define int long long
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
int n,x; 
vi a;
int dp[501][502][501];
int f(int idx,int prev,int curr_x){
    if(idx==n) return 0;
    int& ans = dp[idx][prev+1][curr_x];
    if(ans!=-1) return ans;
    ans = INF;
    if(a[idx]>=prev){ // can skip
        ans = min(ans,f(idx+1,a[idx],curr_x));
    }
    if(curr_x>=prev and a[idx]>curr_x) ans = min(ans,1+f(idx+1,curr_x,a[idx]));
    return ans;
};
// Main Function
void solve() {
    cin>>n>>x;
    a.resize(n);
    fr(i,n) cin>>a[i];
    fr(i,n) fr(j,502) fr(k,501) dp[i][j][k] = -1;
    int ans = f(0,-1,x);
    if(ans==INF) ans = -1;
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}