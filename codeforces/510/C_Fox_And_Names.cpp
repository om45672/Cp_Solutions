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
const int N = 26;
// Main Function
void solve() {
   int n;
   cin>>n;
   vector<string> s(n);
   fr(i,n) cin>>s[i];
   vector<vi> adj(N);
   vi indeg(N,0),vis(N,0);
   fr(i,n) for(auto& it: s[i]) vis[it-'a'] = 1;
   for(int i=1;i<n;++i){
    int j = 0;
    while(j<sz(s[i-1]) and j<sz(s[i]) and s[i-1][j]==s[i][j]) j++;
    if(j==sz(s[i]) and sz(s[i])<sz(s[i-1])) print("Impossible");
    if(j<sz(s[i-1]) and j<sz(s[i])){
        int u = s[i-1][j]-'a';
        int v = s[i][j]-'a';
        adj[u].pb(v);
    }
   }
   fr(i,N) for(auto& it: adj[i]) indeg[it]++;
   vi topo;
   fr(i,N) if(!indeg[i]) topo.pb(i);
   string ans = "";
   fr(i,sz(topo)){
    ans+=char(topo[i]+'a');
    for(auto& it: adj[topo[i]]){
        if(!--indeg[it]) topo.pb(it);
    }
   }
   if(sz(ans)!=N) print("Impossible");
   print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}