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
vi c;
vector<string> a;
const int N = 1e5+4;
int dp[N][2];
bool chk(int id1, int id2, bool prev_rev, bool curr_rev) {
    string s1 = a[id1];
    string s2 = a[id2];
    if(prev_rev) reverse(all(s1));
    if(curr_rev) reverse(all(s2));
    return s1<=s2;
}
int f(int idx=0,bool rev = 0){
    if(idx==n) return 0;
    int& ans = dp[idx][rev];
    if(ans!=-1) return ans;
    if(idx==0){
       return ans = min(f(idx+1,0),c[idx]+f(idx+1,1));
    }
    ans = LINF;
    if(chk(idx-1,idx,rev,0)) ans = min(ans,f(idx+1,0));
    if(chk(idx-1,idx,rev,1)) ans = min(ans,c[idx]+f(idx+1,1));
    return ans;
}
// Main Function
void solve() {
    cin>>n;
    c.resize(n);
    fr(i,n) cin>>c[i];
    a.resize(n);
    fr(i,n) cin>>a[i];
    memset(dp,-1,sizeof dp);
    int ans =f();
    if(ans>=LINF) print(-1);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}