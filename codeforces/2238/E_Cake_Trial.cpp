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
int n;
string s;
int dp[502][502][502];
int f(int idx=0,int maxi=0,int curr=0){
    maxi = max(maxi,curr);
    if(idx==n)
        return -maxi;
    int &ans = dp[idx][maxi][curr];
    if(ans!=-1)
        return ans;
    ans = INT_MIN;
    if(s[idx]=='T'){
        ans = max(ans,f(idx + 1, max(maxi,curr-1), max(0,curr-1)));
    } else if(s[idx]=='F'){
        ans = max(ans, 1+f(idx + 1, max(maxi,curr + 1), max(0, curr + 1)));
    } else{
        ans = max(ans, f(idx + 1, max(maxi,curr-1), max(0,curr-1)));
        ans = max(ans, 1+f(idx + 1, max(maxi,curr + 1), max(0, curr + 1)));
    }
    return ans;
}
// Main Function
void solve() {
    cin >> n;
    cin >> s;
    fr(i, n + 1) fr(j, n + 1) fr(k, n + 1) dp[i][j][k] = -1;
    print(f());
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}