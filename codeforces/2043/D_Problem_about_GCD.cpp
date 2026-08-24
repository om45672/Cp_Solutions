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
    int l,r,G;
    cin>>l>>r>>G;
    int sm = ((l+G-1)/G),gr=(r/G);
    if(sm>gr) print("-1 -1");
    pii ans = {-1,-1};
    rep(a,sm,min(gr,sm+10)) rep(b,max(sm,gr-10),gr){
        if(a>b) continue;
        if(gcd(a,b)!=1) continue;
        if(ans.ff==-1 or b-a>ans.ss-ans.ff or (b-a==ans.ss-ans.ff and a<ans.ff)) ans = {a,b};
    }
    if(ans.ff==-1) print("-1 -1");
    cout<<ans.ff*G<<" "<<ans.ss*G<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}