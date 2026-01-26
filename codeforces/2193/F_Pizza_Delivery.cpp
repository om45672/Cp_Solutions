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
    int n,sx,sy,tx,ty;
    cin >> n >> sx >> sy >> tx >> ty;
    vector<pair<int,int>> a(n);
    for(auto &x:a)cin >> x.first;
    for(auto &x:a)cin >> x.second;
    map<int,pair<int,int>> mp;
    for(auto [x,y]:a){
        if(!mp.count(x))mp[x]={y,y};
        mp[x].first=min(mp[x].first,y);
        mp[x].second=max(mp[x].second,y);
    }
    int pl=sy,pr=sy;
    ll vl=0,vr=0;
    for(auto [_,e]:mp){
        auto [l,r]=e;
        tie(vl,vr)=make_pair(r-l+min(vl+abs(r-pl),vr+abs(r-pr)),r-l+min(vl+abs(l-pl),vr+abs(l-pr)));
        pl=l,pr=r;
    }
    cout << min(vl+abs(ty-pl),vr+abs(ty-pr))+tx-sx << "\n";
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}