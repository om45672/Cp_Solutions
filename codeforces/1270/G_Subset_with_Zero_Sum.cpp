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
// just have to find subset with sum 0, but 2700 rated kyu??

// Main Function
void solve() {
    int n; cin>>n;
    vi a(n); fr(i,n) cin>>a[i];
    vi p(n+1);
    rep(i,1,n) p[i] = i-a[i-1];
    // just print a cycle of the perm and done...
    vi vis(n+1,0),pos(n+1,-1);
    rep(s,1,n){
        if(vis[s]!=0) continue;
        vi path;
        auto node = s;
        while(!vis[node]){
            vis[node] = 1;
            pos[node] = sz(path);
            path.pb(node);
            node = p[node];
        }
        if(vis[node]==1){
            int st = pos[node];
            cout<<sz(path)-st<<endl;
            for(int i=st;i<sz(path);++i) cout<<path[i]<<" ";
            cout<<endl;
            return ;
        }
        for(auto& it: path)  vis[it] = 2;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}