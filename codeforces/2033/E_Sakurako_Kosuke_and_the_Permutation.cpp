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
    vi p(n); fr(i,n) cin>>p[i],--p[i];
    vector<pair<int,int>> vis(n,{0,0});
    int ans = 0;
    fr(i,n){
        if(vis[i].ff and vis[i].ss) continue;
        int opt1 = -1,opt2=-1;
        if(!vis[i].ff){
            int j = i;
            while(!vis[j].ff){
                vis[j].ff = 1;
                j = p[j];
                opt1++;
            }
        }
        if(!vis[i].ss){
            int j = i;
            while(!vis[j].ss){
                vis[j].ss = 1;
                j = p[p[j]];
                opt2++;
            }
        }
        if(opt1==-1) opt1=LINF;
        if(opt2==-1) opt2=LINF;
        ans+=min(opt1,opt2);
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