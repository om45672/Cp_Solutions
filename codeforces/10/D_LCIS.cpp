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

// Main Function
void solve() {
    int n; cin>>n;
    vi a(n); fr(i,n) cin>>a[i];
    int m; cin>>m;
    vi b(m); fr(i,m) cin>>b[i];
    vi dp(m,0),par(m,-1);
    fr(i,n){
        int curr = 0;
        int best = -1;
        fr(j,m){
            if(a[i]==b[j]){
                if(curr+1>dp[j]){
                    dp[j] = curr+1;
                    par[j] = best;
                }
            }
            else if(b[j]<a[i]){
                if(dp[j]>curr){
                    curr = dp[j];
                    best =j;
                }
            }
        }
    }
    int len = 0,pos = -1;
    fr(j,m) if(dp[j]>len) len = dp[j],pos=j;
    cout<<len<<endl;
    vi lcis;
    while(pos!=-1) lcis.pb(b[pos]),pos=par[pos];
    reverse(all(lcis));
    for(auto& it: lcis) cout<<it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}