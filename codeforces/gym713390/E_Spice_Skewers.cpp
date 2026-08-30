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
    int n,m; cin>>n>>m;
    vector<vi> adj(n+1);
    vi deg(n+1,0),single(n+1,0);
    fr(i,m){
        int t; cin>>t;
        if(t&1){
            int u; cin>>u;
            single[u] = 1;
        } else{
            int u,v; cin>>u>>v;
            adj[u].pb(v);
            adj[v].pb(u);
            deg[u]++,deg[v]++;
        }
    }
    rep(i,1,n){
        if(deg[i]>2 or (deg[i]==0 and !single[i])) print("impossible");
    }
    vi vis(n+1,0);
    vector<array<int,3>> res; 
    rep(i,1,n){
        if(!vis[i] and deg[i]<=1){
            int curr = i,prev=0;
            while(curr){
                vis[curr] = 1;
                if(single[curr]) res.pb({1,curr,0});
                int nxt = 0;
                for(auto& it: adj[curr]){
                    if(it!=prev){
                        nxt = it;
                        break;
                    }
                }
                if(nxt!=0) res.pb({2,curr,nxt});
                prev = curr;
                curr = nxt;
            }
        }
    }
    rep(i,1,n) if(!vis[i]) print("impossible");
    cout<<m<<'\n';
    for(auto& [t,u,v]: res){
        if(t==1) cout<<t<<" "<<u<<'\n';
        else cout<<t<<" "<<u<<" "<<v<<'\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}