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
string s; 
int n;
int m; 
ll dp[1<<18][101];
ll f(int mask,int curr){
    if(mask==0) return curr==0;
    ll& ans = dp[mask][curr];
    if(ans!=-1) return ans;
    ans = 0;
    for(int i=0;i<sz(s);++i){
        if(!(mask&(1<<i))) continue;
        if(s[i]=='0' and mask==(1<<n)-1) continue;
        if(i and s[i]==s[i-1] and (mask&(1<<(i-1)))) continue;
        int newmask = mask^(1LL<<i);
        int newcurr = (curr*10+(s[i]-'0'))%m;
        ans = (ans+f(newmask,newcurr));
    }
    return ans;
}
// Main Function
void solve() {
    memset(dp,-1,sizeof dp);
    cin>>s;
    sort(all(s));
    n = sz(s);
    cin>>m;
    int full = (1<<n)-1;
    cout<<f(full,0)<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}