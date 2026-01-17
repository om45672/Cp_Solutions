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
int n;
vi a;
vector<vi> dp;
int f(int idx,int prev){
    if(idx==n) return (prev==1)?2:0;
    int& ans =dp[idx][prev];
    if(ans!=-1) return ans;
    ans = LINF;
    int curr = a[idx]&1;
    if(prev==1){ 
        if(curr==1) ans = 1+f(idx+1,0);
        else ans = 2+f(idx+1,0);
    }
    else{ 
       if(curr==1) ans =f(idx+1,1);
       else ans = f(idx+1,0);
    }
    return ans;
}
// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    int gc = 0;
    fr(i,n) cin>>a[i],gc = gcd(gc,a[i]);
    if(gc>1){
        yes;
        print(0);
    }
    dp.assign(n,vi(2,-1));
    yes;
    cout<<f(1,a[0]&1)<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}