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
const int MOD = 998244353;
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
inline int add(int x,int y){
    return (x+y)%MOD;
};
int n;
string s;
int dp[101][101][101][3][2][2];
int f(int idx=0,int taken =0,int curr =0,int prev = 2,bool ok = 0,bool found = 0){ // 0 = ( 1 = ) 
    if(idx==n){
        if(curr == 0 and found) return taken-2;
        return 0;
    }
    int& ans =dp[idx][taken][curr][prev][ok][found];
    if(ans!=-1) return ans;
    ans = f(idx+1,taken,curr,prev,ok,found); // just skip
    if(s[idx]==')'){
        if(curr){
            ans = add(ans,f(idx+1,taken+1,curr-1,1,ok,found));
        }
    }
    else{ // (
        int newfound = found;
        if(ok) newfound = 1;
        int newok = ok;
        if(prev==1) newok = 1;
        ans = add(ans,f(idx+1,taken+1,curr+1,0,newok,newfound));
    }
    return ans;
}
// Main Function
void solve() {
    cin>>n;
    cin>>s;
    memset(dp,-1,sizeof dp);
    cout<<f()<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}