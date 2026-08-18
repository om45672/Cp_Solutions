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
int p;
int F(int x,int y){
    int lower = ((x+p-1)/p)*p;
    int upper = (y/p)*p;
    return (upper-lower)/p  + (lower>=x and upper<=y);
}
double get(pii seg1,pii seg2){
    auto [x1,y1] = seg1;
    auto [x2,y2] = seg2;
    int d1 = y1-x1+1,d2=y2-x2+1;
    double den = (1.0/d1)*(1.0/d2);
    den*=2000.0;
    int f1 = F(x1,y1);
    int f2 = F(x2,y2);
    int c1 = f1*d2;
    int c2 = f2*d1;
    int c12 = f1*f2;
    int ans = c1+c2-c12;
    den*=1.0*ans;
    return den;
}
// Main Function
void solve() {
    int n; cin>>n>>p;
    vector<pii> arr(n);
    for(auto& [x,y]: arr) cin>>x>>y;
    double ans = 0.0;
    for(int i=0;i<n;++i){
        int prev = (i-1+n)%n;
        ans+=get(arr[i],arr[prev]);
    }
    cout<<fixed<<setprecision(9)<<ans<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}