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
int dp[65][2][2][2];
int n;
int f(int bit = 60,int c=1,int a=0,int need=0){
    if(bit<0) return need==0 and a==1;
    int& ans = dp[bit][c][a][need];
    if(ans!=-1) return ans;
    ans = 0;
    int curr_bit = (n>>bit)&1;
    for(int ba=0;ba<=1;++ba){
        for(int bc=0;bc<=1;++bc){
            if(c and bc>curr_bit) continue;
            if(!a and ba>bc) continue;
            if(need == 1 and (ba&bc)==0) continue;
            if(need == 0 and (ba&bc)==1) continue;
            int nc = c and (bc==curr_bit);
            int na = a or (ba<bc);
            int next = ba^bc;
            ans = (ans+f(bit-1,nc,na,next))%MOD;
        }
    }
    return ans;
}
// Main Function
void solve() {
    cin>>n;
    memset(dp,-1,sizeof(dp));
    cout<<f()<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}