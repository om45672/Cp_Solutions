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
    vi a(n+1); rep(i,1,n) cin>>a[i];
    int sum = accumulate(all(a),0LL);
    if(sum%n!=0) print(-1);
    int tar = sum/n;
    vector<array<int,3>> ans;
    rep(i,2,n){
        if(a[i]%i==0){
            ans.pb({i,1,a[i]/i});
            a[1]+=a[i];
            a[i] = 0;
        }
        else{
            int need = i-(a[i]%i);
            ans.pb({1,i,need});
            a[1]-=need;
            a[i--]+=need;
        }
    }
    rep(i,2,n) ans.pb({1,i,tar});
    cout<<sz(ans)<<'\n';
    for(auto& [x,y,z]: ans) cout<<x<<" "<<y<<" "<<z<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}