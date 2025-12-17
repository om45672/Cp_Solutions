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
#define mp make_pair
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
string s,t; 
int n;
vector<vi> dp;
int f(int idx=0,int par=0){
    if(idx==n) return 0;
    int &ans = dp[idx][par];
    if(ans!=-1) return ans;
    ans = 0;
    int newpar = par^(s[idx]=='1');
    if(!newpar){
        if(t[idx]=='0') ans = 0+f(idx+1,newpar);
        else{
            ans = min(f(idx+1,newpar),f(idx+1,!newpar))+1;
        }
    }
    else{
        if(t[idx]=='1') ans = 0+f(idx+1,newpar);
        else ans = min(f(idx+1,newpar),f(idx+1,!newpar))+1;
    }
    return ans;
}
// Main Function
void solve() {
    cin>>s>>t;
    n =s.size();
    dp.assign(n+1,vi(2,-1));
    cout<<f()<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}