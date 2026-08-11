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
/*
    s1: convert 2-ECC to SCC using robinson or tarjans
    s2: now it's reduced a forest so only 1 simple path through lca
    s3: use diff array to mark the whole path
    s4: If for some node up = 1 and down = 1 then no else yes
*/
// Main Function
void solve() {
    int n,m,q; cin>>n>>m>>q;
    vector<vector<pii>> adj(n+1);
    fr(i,m){
        int u,v; cin>>u>>v;
        adj[u].eb(v,i);
        adj[v].eb(u,i);
    }
    vi dfn(n+1,0),low(n+1,0),comp(n+1,0);
    vi vis(m,0);
    stack<int> st;
    int timer = 0,comp_cnt = 0;
    
    auto tarjan = [&](this auto&& self,int u)->void{
        dfn[u] = low[u] = ++timer;
        st.push(u);
        for(auto& [v,id]: adj[u]){
            if(vis[id]) continue;
            vis[id] = 1;
            if(dfn[v]){
                low[u] = min(low[u],dfn[v]);
            } else{
                self(v);
                low[u] = min(low[u],low[v]);
            }
        }
        if(dfn[u]==low[u]){
            comp_cnt++;
            while(1){
                int v = st.top(); st.pop();
                comp[v] = comp_cnt;
                if(u==v) break;
            }
        }
    };
    rep(i,1,n) if(!dfn[i]) tarjan(i);
    vector<vi> tree(comp_cnt+1);
    rep(u,1,n){
        for(auto& [v,id]: adj[u]){
            if(comp[u]!=comp[v]){
                tree[comp[u]].pb(comp[v]);
            }
        }
    }
    rep(i,1,comp_cnt){
        sort(all(tree[i]));
        tree[i].erase(unique(all(tree[i])),end(tree[i]));
    }
    // now LCA
    vi depth(comp_cnt+1,0),root(comp_cnt+1,0);
    vector<vi> par(comp_cnt+1,vi(20,0));
    auto dfs_tree = [&](this auto&& self,int u,int p,int r)->void{
        root[u] = r;
        par[u][0] = p;
        rep(i,1,19) par[u][i] = par[par[u][i-1]][i-1];
        for(auto& v: tree[u]){
            if(v!=p){
                depth[v] = 1+depth[u];
                self(v,u,r);
            }
        }
    };
    rep(i,1,comp_cnt) if(!root[i]) dfs_tree(i,0,i);

    auto get_lca = [&](int u,int v)->int{
        if(depth[u]<depth[v]) swap(u,v);
        per(i,19,0){
            if(depth[u]-(1<<i)>=depth[v]) u = par[u][i];
        }
        if(u==v) return u;
        per(i,19,0){
            if(par[u][i]!=par[v][i]){
                u = par[u][i];
                v = par[v][i];
            }
        }
        return par[u][0];
    };
    vi up(comp_cnt+1,0),down(comp_cnt+1,0);
    fr(i,q){
        int s,d; cin>>s>>d;
        int cs = comp[s],cd = comp[d];
        if(cs==cd) continue;
        if(root[cs]!=root[cd]){
            cout<<"No\n";
            exit(0);
        }
        int lca = get_lca(cs,cd);
        up[cs]++,up[lca]--;
        down[cd]++,down[lca]--;
    }
    auto dfs = [&](this auto&& self,int u,int p)->void{
        for(auto& v: tree[u]){
            if(v!=p){
                self(v,u);
                up[u]+=up[v];
                down[u]+=down[v];
            }
        }
        if(up[u]>0 and down[u]>0){
            cout<<"No\n";
            exit(0);
        }
    };
    rep(i,1,comp_cnt){
        if(root[i]==i) dfs(i,0);
    }
    cout<<"Yes"<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}