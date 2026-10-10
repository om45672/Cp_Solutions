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
int n;
vi a;
// Main Function
void solve() {
    cin>>n;
    a.resize(n+1);
    fr(i,n) cin>>a[i+1];
   vector<pii> forbidden;
    rep(i,1,n){
        int l = a[i]*i,r=min(n-1,((a[i]+1)*i)-1);
        if(l<=n-1) forbidden.pb({l,r});
    }
    sort(all(forbidden));
    int end = -1;
    set<int> st; rep(i,0,n-1) st.insert(i);
    for(auto& [l,r]: forbidden){
        l = max(l,end);
        rep(i,l,r) if(st.count(i)) st.erase(i);
        end = max(end,r);
    }
    vi vec(all(st));
    int m = vec.size();
    vi maxi(m+2,0);
    rep(x,1,n){
        fr(s,a[x]){
            int l = s*x,r=min(n-1,((s+1)*x)-1);
            if(l>=n) continue;
            int L = lower_bound(all(vec),l)-begin(vec)+1;
            int R = upper_bound(all(vec),r)-begin(vec);
            if(L<=R) maxi[R+1] = max(maxi[R+1],L);
        }
    }
    rep(i,1,m+1) maxi[i] = max(maxi[i],maxi[i-1]);
    vi dp(m+1,0),pref(m+2,0);
    dp[0] = pref[1] = 1;
    rep(i,1,m){
        int mini = maxi[i];
        dp[i] = (pref[i]-pref[mini]+MOD)%MOD;
        pref[i+1] = (pref[i]+dp[i])%MOD;
    }
    int mini = maxi[m+1],
    ans = (pref[m+1]-pref[mini]+MOD)%MOD;
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}