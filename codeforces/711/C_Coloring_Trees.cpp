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
int n,m,k;
vi c;
vector<vi> p;
int dp[101][102][102];
int f(int idx = 0,int prev = 101,int seg = 0){
    if(seg>k) return LINF;
    if(idx==n) return (seg==k?0:LINF);
    int& ans = dp[idx][prev][seg];
    if(ans!=-1) return ans;
    ans = LINF;
    if(c[idx]){
        int newseg = seg+(c[idx]!=prev);
        ans = min(ans,f(idx+1,c[idx],newseg));
    }
    else{
        rep(i,1,m){
            int newseg = seg+(i!=prev);
            ans = min(ans,p[idx][i-1]+f(idx+1,i,newseg));
        }
    }
    return ans;
}
// Main Function
void solve() {
    cin>>n>>m>>k;
    c.resize(n),p.resize(n,vi(m));
    for(auto& it: c) cin>>it;
    for(auto& it: p) for(auto& i: it) cin>>i;
    memset(dp,-1,sizeof dp);
    int ans = f();
    if(ans==LINF) print(-1);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}