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
int n,k;
vi c;
int vis[501][501];
bitset<501> dp[501][501];
bitset<501> f(int idx=0,int sum=0){
    if(idx==n){
        bitset<501> bs;
        if(sum==k) bs[0] = 1;
        return bs;
    }
    if(vis[idx][sum]) return dp[idx][sum];
    auto& ans = dp[idx][sum];
    ans&=0;
    ans|=f(idx+1,sum);
    if(c[idx]+sum<=k){
        auto take = f(idx+1,c[idx]+sum);
        ans|=take;
        ans|=(take<<c[idx]);
    }
    vis[idx][sum]=1;
    return ans;
}

// Main Function
void solve() {
    memset(vis,0,sizeof vis);
    fr(i,501) fr(j,501) dp[i][j]&=0;
    cin>>n>>k;
    c.resize(n);
    fr(i,n) cin>>c[i];
    auto bs = f();
    vi ans;
    fr(i,501) if(bs[i]) ans.pb(i);
    cout<<sz(ans)<<endl;
    for(auto& it: ans) cout<<it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}