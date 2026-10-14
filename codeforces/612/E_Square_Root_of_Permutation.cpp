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
    auto ans = p;
    vi vis(n,0);
    map<int,vector<vi>> even_cyc;
    fr(i,n){
        if(vis[i]) continue;
        int j = i;
        vi cycle;
        while(!vis[j]){
            cycle.pb(j);
            vis[j] = 1;
            j = p[j];
        }
        int m = sz(cycle);
        if(m&1){
            int kk= (m+1)/2;
            fr(k,m) ans[cycle[k]] = cycle[(k+kk)%m];
        } else even_cyc[m].pb(cycle);
    }
    for(auto& [len,cycles]: even_cyc){
        if(sz(cycles)&1) print(-1);
        for(int i{};i<sz(cycles);i+=2){
            auto& c1 = cycles[i];
            auto& c2 = cycles[i+1];
            fr(j,len){
                ans[c1[j]] = c2[j];
                ans[c2[j]] = c1[(j+1)%len];
            }
        }
    }
    for(auto& it: ans) cout<<it+1<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}