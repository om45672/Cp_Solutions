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
    int n; cin>>n;
    int x,y; cin>>x>>y;
    vi p(n);
    fr(i,n) cin>>p[i];
    vi mid,rem;
    int mini = LINF,id = 0;
    rep(i,x,y-1){
        if(p[i]<mini){
            mini = p[i],id=i;
        }
    }
    int len = y-x;
    fr(i,len) mid.pb(p[x+(id-x+i)%len]);
    fr(i,n){
        if(i>=x and i<y) continue;
        rem.pb(p[i]);
    }
    int i=0;
    while(i<sz(rem) and rem[i]<mid[0]) cout<<rem[i++]<<" ";
    for(auto& it: mid) cout<<it<<" ";
    while(i<sz(rem)) cout<<rem[i++]<<" ";
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}