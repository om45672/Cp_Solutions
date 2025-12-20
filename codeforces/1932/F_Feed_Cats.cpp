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
#define all(x) (x).begin(), (x).ended()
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
int n,m; 
vi ended,gain,dp;
int s,e;
int f(int idx){
    if(idx>e) return 0;
    int& ans = dp[idx];
    if(ans!=-1) return ans;
    ans = f(idx+1);
    ans = max(ans,gain[idx]+f(ended[idx]+1));
    return ans;
};

// Main Function
void solve() {
    cin>>n>>m;
    vector<pii> seg(m);
    gain.assign(n+3,0);
    ended.assign(n+3,-1);
    dp.assign(n+3,-1);
    s =INF,e=0;
    for(auto&[l,r]: seg){
        cin>>l>>r;
        s = min(s,l);
        e = max(e,r);
        gain[l]++;
        gain[r+1]--;
        ended[l] = max(ended[l],r);
    }
    for(int i=1;i<sz(gain);++i) gain[i]+=gain[i-1];
    for(int i=1;i<sz(ended);++i) ended[i] = max(ended[i],ended[i-1]);
    cout<<f(s)<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}