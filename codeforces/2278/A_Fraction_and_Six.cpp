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

// Main Function
void solve() {
    int n,m; cin>>n>>m;
    string s,t; cin>>s>>t;
    map<int,int> f1,f2;
    for(auto& it: s) f1[it]++;
    for(auto& it: t) f2[it]++;
    for(int ch=0;ch<256;++ch){
        int mini = min(f1[ch],f2[ch]);
        f1[ch]-=mini,f2[ch]-=mini;
    }
    string res;
    for(auto [v,f]: f1) while(f--) res+=char(v);
    for(auto [v,f]: f2) if(f) print("NO");
    sort(all(res));
    (res=="isx")? yes: no;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin>>_;
    while (_ --> 0x0) solve();
    return 0;
}