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
    int n; cin>>n;
    vi a(n);
    fr(i,n) cin>>a[i];
    map<int,int> mpp;
    auto get = [&](int x)-> bool{
        if(x<0 or x+4>=n) return false;
        return true;
    };
    auto rm = [&](int x)->void{
        if(x<0 or x+4>=n) return ;
        mpp[a[x]+a[x+2]-a[x+4]]--;
    };
    auto add = [&](int x)->void{
        if(x<0 or x+4>=n) return ;
        mpp[a[x]+a[x+2]-a[x+4]]++;
    };
    fr(i,n) if(get(i)) mpp[a[i]+a[i+2]-a[i+4]]++;
    int ans = 0;
    vi trav = {-4,-2,0,2,4};
    fr(i,n){
        if(!get(i)) continue;
        for(auto& dx: trav) rm(i+dx);
        ans+=mpp[a[i]+a[i+2]-a[i+4]];
        for(auto& dx: trav) add(i+dx);
    }
    print(ans/2);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}