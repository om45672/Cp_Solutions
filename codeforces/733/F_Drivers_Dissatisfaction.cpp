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
const int MAXN = 200005;
const int LOG =20;
int n,m,S;
int edge_u[MAXN],edge_v[MAXN],edge_w[MAXN],edge_c[MAXN];
vector<pii> adj[MAXN];
bool in_mst[MAXN];
pii max_edge[MAXN][LOG];
int up[MAXN][LOG],depth[MAXN];
struct DSU{
    vi par;
    DSU(int n){
        par.resize(n);
        iota(all(par),0);
    }
    int find(int x){
        return x==par[x]?x:par[x]=find(par[x]);
    }
    bool merge(int u,int v){
        u = find(u),v=find(v);
        if(u!=v){
            par[u]=v;
            return 1;
        }
        return 0;
    }
};
void dfs(int u,int p,int d,int w,int id){
    depth[u] = d;
    up[u][0] = p;
    max_edge[u][0] = {w,id};
    for(int i=1;i<LOG;++i){
        up[u][i] = up[up[u][i-1]][i-1];
        max_edge[u][i] = max(max_edge[u][i-1],max_edge[up[u][i-1]][i-1]);
    }
    for(auto& edge: adj[u]){
        if(edge.ff!=p){
            dfs(edge.ff,u,d+1,edge_w[edge.ss],edge.ss);
        }
    }
}
pii path_query(int u,int v){
    pii res = {-1,-1};
    if(depth[u]<depth[v]) swap(u,v);
    for(int i=LOG-1;i>=0;--i){
        if(depth[u]-(1<<i)>=depth[v]){
            res = max(res,max_edge[u][i]);
            u = up[u][i];
        }
    }
    if(u==v) return res;
    for(int i=LOG-1;i>=0;--i){
        if(up[u][i]!=up[v][i]){
            res = max(res,max(max_edge[u][i],max_edge[v][i]));
            u =up[u][i];
            v =up[v][i];
        }
    }
    return max(res,max(max_edge[u][0],max_edge[v][0]));
}
// Main Function
void solve() {
    cin>>n>>m;
    fr(i,m) cin>>edge_w[i];
    fr(i,m) cin>>edge_c[i];
    vector<pii> sorted_edges;
    fr(i,m){
        cin>>edge_u[i]>>edge_v[i];
        sorted_edges.pb({edge_w[i],i});
    }
    cin>>S;
    sort(all(sorted_edges));
    DSU dsu(n+1);
    int total =0;
    for(auto& p: sorted_edges){
        int id = p.second;
        if(dsu.merge(edge_u[id],edge_v[id])){
            in_mst[id] = 1;
            total+=edge_w[id];
            adj[edge_u[id]].pb({edge_v[id],id});
            adj[edge_v[id]].pb({edge_u[id],id});
        }
    }
    dfs(1,1,0,0,-1);
    int min_ans = LINF;
    int red_id=-1,rem_id=-1;
    fr(i,m){
        int curr_val;
        int curr_rm = -1;
        int reduction = S/edge_c[i];
        if(in_mst[i]){
            curr_val = total-reduction;
        }
        else{
            pii mx = path_query(edge_u[i],edge_v[i]);
            curr_val = total-mx.first+edge_w[i]-reduction;
            curr_rm = mx.second;
        }
        if(curr_val<min_ans){
            min_ans = curr_val;
            red_id = i;
            rem_id = curr_rm;
        }
    }
    cout<<min_ans<<endl;
    fr(i,m){
        if(in_mst[i] and i!=rem_id){
            cout<<i+1<<" "<<(i==red_id?edge_w[i]-S/edge_c[i]:edge_w[i])<<endl;
        }
        else if(!in_mst[i] and i==red_id){
            cout<<i+1<<" "<<edge_w[i]-S/edge_c[i]<<endl;
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}