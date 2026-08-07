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
int f(vi& a,vi& b,int n,int m){
   vi both(sz(a)+sz(b));
   merge(all(a),all(b),begin(both));
   both.erase(unique(all(both)),end(both));
   reverse(all(both));
   int ans =0,ca=0,cb=0,tot=0;
   for(auto& it: both){
    if(tot==n+m-1) break;
    bool in_a = binary_search(all(a),it);
    bool in_b = binary_search(all(b),it);
    if(in_a and !in_b){
        if(ca==n) continue;
        ca++;
    } else if(in_b and !in_a){
        if(cb==m) continue;
        cb++;
    }
    ans+=it;
    tot++;
   }
   return ans;
}
// Main Function
void solve() {
    int n,m,x,y; cin>>n>>m>>x>>y;
    vi a(x),b(y);
    for(auto& it: a) cin>>it;
    for(auto& it: b) cin>>it;
    print(max(f(a,b,n,m),f(b,a,m,n)));
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}