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
const int MAXX = 200'005;
const int LOG = 20;
struct Edge{
    int u,v,w,id;
    bool in_mst;
};
vector<Edge> all_edges;
vector<pii> adj[MAXX];
int par[MAXX],depth[MAXX];
int up[MAXX][LOG];
int max_w[MAXX][LOG];
int mst_weight = 0;
int ans[MAXX];
void init(int n){
    rep(i,1,n) par[i] = i;
}
int find(int x){
    return x==par[x]?x:par[x]=find(par[x]);
}
void merge(int a,int b){
    a =find(a),b=find(b);
    if(a!=b) par[b] = a;
}
void dfs(int u=1,int p=1,int w=0,int d=0){
    depth[u] =d;
    up[u][0] = p;
    max_w[u][0] = w;
    rep(i,1,LOG-1){
        up[u][i] = up[up[u][i-1]][i-1];
        max_w[u][i] = max(max_w[u][i-1],max_w[up[u][i-1]][i-1]);
    }
    for(auto& it: adj[u]){
        if(it.first!=p) dfs(it.ff,u,it.ss,d+1);
    }
}
bool cmp(const Edge &a, const Edge &b){
    return a.w<b.w;
}
int get_maxi(int u,int v){
    int res = 0;
    if(depth[u]<depth[v]) swap(u,v);
    int diff = depth[u]-depth[v];
    for(int i=LOG-1;i>=0;--i){
        if(diff&(1<<i)){
            res = max(res,max_w[u][i]);
            u = up[u][i];
        }
    }
    if(u==v) return res;
    for(int i=LOG-1;i>=0;--i){
        if(up[u][i]!=up[v][i]){
            res = max({res,max_w[u][i],max_w[v][i]});
            u = up[u][i];
            v = up[v][i];
        }
    }
    res = max({res,max_w[u][0],max_w[v][0]});
    return res;
}
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    all_edges.resize(m);
    fr(i,m){
        cin>>all_edges[i].u>>all_edges[i].v>>all_edges[i].w;
        all_edges[i].id = i;
        all_edges[i].in_mst = false;
    }
    auto temp = all_edges;
    sort(all(temp),cmp);
    init(n);
    int edge_cnt = 0;
    for(auto& it: temp){
        if(find(it.u)!=find(it.v)){
            merge(it.u,it.v);
            mst_weight+=it.w;
            adj[it.u].pb({it.v,it.w});
            adj[it.v].pb({it.u,it.w});
        }
    }
    dfs();
    fr(i,m){
        int u = all_edges[i].u;
        int v = all_edges[i].v;
        int w = all_edges[i].w;
        int maxi = get_maxi(u,v);
        int curr = mst_weight-maxi+w;
        cout<<curr<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}