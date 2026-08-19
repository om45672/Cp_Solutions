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
const int N = 1e6+300;
int bit[N+5];
void add(int i,int v){
    for(;i<=N;i+=i&-i) bit[i]+=v;
}
int get(int i){
    int s = 0;
    for(;i>0;i-=i&-i) s+=bit[i];
    return s;
}
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    fr(i,n) cin>>a[i];
    vi pref(n,0),suff(n,0);
    const int OFF = 23;
    map<int,int> mpp;
    for(int i=0;i<n;++i){
        mpp[a[i]]++;
        pref[i] = mpp[a[i]];
    }
    mpp.clear();
    for(int i=n-1;i>=0;--i){
        mpp[a[i]]++;
        suff[i] = mpp[a[i]];
        add(suff[i]+OFF,1);
    }
    int ans = 0;
    fr(i,n){
        add(suff[i]+OFF,-1);
        ans+=get(pref[i]+OFF-1);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}