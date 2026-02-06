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
int n,m; 
vector<vector<pii>> adj;
vector<vi> nxt,mini;
vi depth;
const int LOG = 20;
void get_nxt(int node = 0,int par = -1,int d=1,int prevwt=LINF){
    depth[node] = d;
    nxt[0][node] = par;
    mini[0][node] = prevwt;
    for(auto& [it,wt]: adj[node]){
        if(it==par) continue;
        get_nxt(it,node,1+d,wt);
    }
}
int get_mini(int u,int v){
    if(depth[v]>depth[u]) swap(u,v);
    int ans = LINF;
    int diff = depth[u]-depth[v];
    fr(i,LOG){
        if((diff>>i)&1){
            ans = min(ans,mini[i][u]);
            u = nxt[i][u];
        }
    }
    if(u==v) return ans;
    per(i,LOG-1,0){
        if(nxt[i][u]!=-1 and nxt[i][u]!=nxt[i][v]){
            ans = min({ans,mini[i][u],mini[i][v]});
            u = nxt[i][u],v=nxt[i][v];
        }
    }
    ans = min({ans,mini[0][u],mini[0][v]});
    return ans;
}
// Main Function
void solve() {
    cin>>n>>m;
    adj.assign(n,{});
    depth.assign(n,0);
    fr(i,m){
        int u,v,w; cin>>u>>v>>w;
        --u,--v;
        adj[u].pb({v,w});
        adj[v].pb({u,w});
    }
    nxt.assign(LOG,vi(n,-1));
    mini.assign(LOG,vi(n,LINF));
    get_nxt();
    for(int i =1;i<LOG;++i){
        fr(j,n){
            if(nxt[i-1][j]!=-1){
                nxt[i][j] = nxt[i-1][nxt[i-1][j]];
                mini[i][j] = min(mini[i-1][j],mini[i-1][nxt[i-1][j]]);
            }
        }
    }
    int q; cin>>q;
    while(q--){
        int a,b; cin>>a>>b;
        --a,--b;
        cout<<get_mini(a,b)<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}