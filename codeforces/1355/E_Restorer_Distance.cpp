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
#define fr(i,n) for(int i: views::iota(0,n))
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global

// Main Function
void solve() {
    int n,a,r,m; cin>>n>>a>>r>>m;
    m = min(m,a+r);
    vi h(n);
    fr(i,n) cin>>h[i];
    int low = 0,high=(int)1e9;
    auto chk = [&](int mid){
        int bg =0,sm=0;
        for(auto& it: h){
            if(it>mid) bg+=it-mid;
            else sm+=mid-it;
        }
        int move = min(bg,sm);
        return move*m+(sm-move)*a+(bg-move)*r;
    };
    while(low<=high){
        int mid = (low+high)>>1;
        if(chk(mid)>chk(mid+1)) low = mid+1;
        else high = mid-1;
    }
    print(min(chk(high),chk(low)));
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}