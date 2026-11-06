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
const int N = 3e5+5;
const int LOG = 19;
const int M = 21;
int n,m,q;
vector<pii> adj[N];
int p[LOG][N];
int tin[N],tout[N],T;
int h[N];
set<pair<int,int>> bad;
int d[M+M][N];
bool u[N];

void dfs(int node=0,int par=0){
    tin[node] = T++;
    p[0][node] = par;
    u[node] = 1;
    for(int i=1;i<LOG;++i) p[i][node] = p[i-1][p[i-1][node]];
    for(auto& [nei,wt]: adj[node]){
        if(!u[nei]){
            h[nei] = h[node]+wt;
            dfs(nei,node);
            if(node<nei) bad.erase({node,nei});
            else bad.erase({nei,node});
        }
    }
    tout[node]=T;
}

bool isAncestor(int a,int b){
    return tin[a]<=tin[b] and tout[a]>=tout[b];
}

int getLCA(int u,int v){
    if(isAncestor(u,v)) return u;
    if(isAncestor(v,u)) return v;
    for(int i=LOG-1;i>=0;--i) if(!isAncestor(p[i][u],v)) u = p[i][u];
    return p[0][u];
}

void dij(int st,int d[N]){
    set<pii> q;
    fr(i,n) d[i] = LINF;
    d[st] = 0;
    q.insert({d[st],st});
    while(!q.empty()){
        int node = q.begin()->ss;
        q.erase(q.begin());
        for(auto& [nei,wt]: adj[node]){
            if(d[nei]>d[node]+wt){
                q.erase({d[nei],nei});
                d[nei] = d[node]+wt;
                q.insert({d[nei],nei});
            }
        }
    }
}

// Main Function
void solve() {
    cin>>n>>m;
    fr(i,m){
        int u,v,w; cin>>u>>v>>w;
        --u,--v;
        adj[u].pb({v,w});
        adj[v].pb({u,w});
    }
    fr(i,n) for(auto& [nei,wt]: adj[i]) if(i<nei) bad.insert({i,nei});
    dfs();

    int cpos = 0;
    for(auto& [u,v]: bad) dij(u,d[cpos++]);
    cin>>q;
    fr(_,q){
        int u,v; cin>>u>>v; --u,--v;
        int lca = getLCA(u,v);
        int ans = h[u]+h[v]-2*h[lca];
        for(int i=0;i<sz(bad);++i) ans = min(ans,d[i][u]+d[i][v]);
        cout<<ans<<'\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}