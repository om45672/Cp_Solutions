#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-prefh")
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
int dp[801][4001];
int cost[4001][4001],pref[4001][4001];

int score(int l,int r){
    return cost[l][r];
}
void f(int i,int l,int r,int optl,int optr){
    if(l>r) return ;
    int mid = (l+r)>>1,temp=optl;
    dp[i][mid] = INF;
    rep(j,optl,min(mid-1,optr)){
        int curr = dp[i-1][j]+score(j+1,mid);
        if(curr<dp[i][mid]){
            dp[i][mid] = curr;
            temp = j;
        }
    }
    f(i,l,mid-1,optl,temp);
    f(i,mid+1,r,temp,optr);
}
// Main Function
void solve() {
    cin>>n>>k;
    fr(i,n){
        fr(j,n){
            cin>>pref[i][j];
            if(j) pref[i][j]+=pref[i][j-1];
        }
    }
    rep(r,1,n){
        per(l,r,1){
            if(l==r) cost[l][r] = 0;
            else{
                int add = pref[r-1][r-1];
                if(l>=2) add-=pref[r-1][l-2];
                cost[l][r] = cost[l][r-1]+add;
            }
        }
    }
    fr(i,n+1) dp[0][i] = INF;
    dp[0][0] = 0;
    rep(i,1,k) f(i,i,n,i-1,n-1);
    cout<<dp[k][n]<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}