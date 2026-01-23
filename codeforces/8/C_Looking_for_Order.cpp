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
int n;
pair<ll,ll> a[25];
ll dp[1<<24];
int par[1<<24];
int take[1<<24],take2[1<<24];
inline ll dist(int i,int j){
    int dx = a[i].ff-a[j].ff;
    int dy = a[i].ss-a[j].ss;
    return dx*dx+dy*dy;
}
// Main Function
void solve() {
    cin>>a[0].ff>>a[0].ss;
    cin>>n;
    rep(i,1,n) cin>>a[i].ff>>a[i].ss;
    int FULL = (1<<n)-1;
    fr(i,FULL+1) dp[i] = INF;
    dp[0] = 0;
    for(int mask = 0;mask<=FULL;++mask){
        if(dp[mask]==INF) continue;
        int i;
        for(i=0;i<n;++i) if(!(mask&(1<<i))) break;
        if(i==n) continue;
        {
            int nmask =  mask|(1<<i);
            ll cost = 2*dist(0,i+1);
            if(dp[nmask]>dp[mask]+cost){
                dp[nmask] = dp[mask]+cost;
                par[nmask] = mask;
                take[nmask] = i;
                take2[nmask] = -1;
            }
        }
        for(int j=i+1;j<n;++j){
            if(mask&(1<<j)) continue;
            int nmask = mask|(1<<i)|(1<<j);
            ll cost = dist(0,i+1)+dist(i+1,j+1)+dist(j+1,0);
            if(dp[nmask]>dp[mask]+cost){
                dp[nmask] = dp[mask]+cost;
                par[nmask] = mask;
                take[nmask] = i;
                take2[nmask] = j;
            }
        }
    } 
    cout<<dp[FULL]<<endl;
    vi path;
    int curr = FULL;
    while(curr){
        int i = take[curr];
        int j = take2[curr];
        if(j==-1){
            if(path.empty() or path.back()!=0)
             path.pb(0);
             path.pb(i+1);
             path.pb(0);
        }
        else{
            if(path.empty() or path.back()!=0)
            path.pb(0);
            path.pb(i+1);
            path.pb(j+1);
            path.pb(0);
        }
        curr = par[curr];
    }
    reverse(all(path));
    for(auto& it: path) cout<<it<<" "; cout<<endl;
}   

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}