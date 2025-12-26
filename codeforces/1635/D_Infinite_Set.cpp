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
inline void add(int& ans,int ad){
    ans+=ad;
    if(ans>=MOD) ans-=MOD;
}
// Main Function
void solve() {
    int n,p; cin>>n>>p;
    vi a(n);
    fr(i,n) cin>>a[i];
    set<int> st(all(a));
    vi vis;
    for(auto& it: a){
        int found = 0;
        int curr = it;
        while(curr>1){
            if((curr&1)) curr = (curr-1)/2;
            else if((curr%4==0)) curr/=4;
            else break;
            if(st.count(curr)){
                found = 1;
                break;
            }
        }
        if(!found) vis.pb(it);
    }
    vi cnt(p+1,0);
    for(auto& it: vis) if(__lg(it)<=p) cnt[__lg(it)]++;
    vi dp(p+1,0);
    int ans = 0;
    fr(i,p){
        dp[i] = cnt[i];
        if(i>=1) add(dp[i],dp[i-1]);
        if(i>=2) add(dp[i],dp[i-2]);
        add(ans,dp[i]);
    }
    cout<<ans<<endl;  
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}