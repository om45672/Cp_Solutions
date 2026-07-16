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
const int MOD = 1e9;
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
const int N = 2e5 + 5;
int n,m;
vector<int> a,b,pref;
int dp[N][2];

int start;

int f(int idx,int flip){
    if(idx<0)
        return (flip ? -start : start);

    int &ans = dp[idx][flip];
    if(ans!=LINF) return ans;

    int nxt = (idx==m-1 ? n : b[idx+1]-1);

    int after = pref[nxt] - pref[b[idx]];

    int cur = flip ? -after : after;

    int val = a[b[idx]-1];
    ans = cur + (flip ? -val : val) + f(idx-1,flip);

    ans = max(ans, cur + (flip ? val : -val) + f(idx-1,flip^1));

    return ans;
}

void solve(){
    cin>>n>>m;

    a.resize(n);
    b.resize(m);
    pref.assign(n+1,0);

    fr(i,n){
        cin>>a[i];
        pref[i+1]=pref[i]+a[i];
    }

    fr(i,m) cin>>b[i];
    sort(b.begin(),b.end());

    start = pref[b[0]-1];

    rep(i,0,m-1)
        fr(j,2)
            dp[i][j]=LINF;

    cout<<f(m-1,0)<<"\n";
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}