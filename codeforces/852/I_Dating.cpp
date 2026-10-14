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
inline long long hilbertOrder(int x, int y, int pw = 21, int rot = 0) {
    if (pw == 0) return 0;

    int h = 1 << (pw - 1);
    int seg;

    if (x < h) {
        seg = (y < h ? 0 : 3);
    } else {
        seg = (y < h ? 1 : 2);
    }

    seg = (seg + rot) & 3;

    static const int rotateDelta[4] = {3, 0, 0, 1};
    int nrot = (rot + rotateDelta[seg]) & 3;

    int nx = x & (x ^ h);
    int ny = y & (y ^ h);

    long long sub = hilbertOrder(nx, ny, pw - 1, nrot);
    long long add = (long long)seg << (2 * pw - 2);

    if (seg == 1 || seg == 2)
        return add + sub;
    else
        return add + ((1LL << (2 * pw - 2)) - sub - 1);
}
struct Q{
    int a,b,lca,id;
};
const int LOG = 20;
vector<vi> adj,up;
vi g,num,tin,tout,flat,depth;
int timer =0 ;
void dfs(int node=1,int par=1,int d=0){
    depth[node] = d;
    tin[node] = ++timer;
    flat[timer] = node;
    up[node][0] = par;
    for(int i=1;i<LOG;++i) up[node][i] = up[up[node][i-1]][i-1];
    for(auto& nei: adj[node]){
        if(nei==par) continue;
        dfs(nei,node,1+d);
    }
    tout[node] = ++timer;
    flat[timer] = node;
}
int get_lca(int u,int v){
    if(depth[u]<depth[v]) swap(u,v);
    int k = depth[u]-depth[v];
    fr(i,LOG) if((k>>i)&1) u = up[u][i];
    if(u==v) return u;
    per(i,LOG-1,0){
        if(up[u][i]!=up[v][i]){
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}
// Main Function
void solve() {
    int n; cin>>n;
    g.assign(n+1,0);
    depth.assign(n+1,0);
    rep(i,1,n) cin>>g[i];
    num.assign(n+1,0);
    rep(i,1,n) cin>>num[i];
    vi temp(begin(num)+1,end(num));
    sort(all(temp)); 
    temp.erase(unique(all(temp)),end(temp));
    rep(i,1,n) num[i] = lower_bound(all(temp),num[i])-begin(temp);
    timer = 0;
    adj.assign(n+1,{});
    fr(i,n-1){
        int u,v; cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    up.assign(n+2,vi(LOG,1));
    tin.assign(n+1,0),tout.assign(n+1,0),flat.assign(2*n+5,0);
    dfs();
    int q; cin>>q;
    vector<Q> queries;
    fr(i,q){
        int a,b; cin>>a>>b;
        if(tin[a]>tin[b]) swap(a,b);
        int lca = get_lca(a,b);
        if(lca==a) queries.pb({tin[a],tin[b],lca,i});
        else queries.pb({tout[a],tin[b],lca,i});
    }
    vi ans(q),fboys(n+1,0),fgirls(n+1,0),vis(n+1,0);
    sort(all(queries),[&](const auto& p,const auto& q){
        return hilbertOrder(p.a,p.b)<hilbertOrder(q.a,q.b);
    });
    int curr_res = 0;
    auto toggle = [&](int idx){
        int u = flat[idx];
        int val = num[u];
        curr_res-=fboys[val]*fgirls[val];
        if(vis[u]){
            if(g[u]) fboys[val]--;
            else fgirls[val]--;
        } else{
            if(g[u]) fboys[val]++;
            else fgirls[val]++;
        }
        curr_res+=fboys[val]*fgirls[val];
        vis[u]^=1;
    };
    int L = 1,R=0;
    fr(i,q){
        int l = queries[i].a,r=queries[i].b,lca=queries[i].lca;
        while(L>l) toggle(--L);
        while(L<l) toggle(L++);
        while(R<r) toggle(++R);
        while(R>r) toggle(R--);
        if(lca!=flat[l] and lca!=flat[r]) toggle(tin[lca]);
        ans[queries[i].id] = curr_res;
        if(lca!=flat[l] and lca!=flat[r]) toggle(tin[lca]);
    }
    fr(i,q) cout<<ans[i]<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}