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
int n,m;
vector<vi> adj,Radj,tree;
vi comp,vis,stk;
vector<pii> edges;
void dfs(int node){
    vis[node] = 1;
    for(auto& it: adj[node]){
        if(vis[it]) continue;
        dfs(it);
    }
    stk.pb(node);
}
void dfs2(int node,int id){
    comp[node] = id;
    vis[node] = 1;
    for(auto& it: Radj[node]){
        if(vis[it]) continue;
        dfs2(it,id);
    }
}
// Main Function
void solve() {
    cin>>n>>m;
    adj.assign(n+1,{});
    Radj.assign(n+1,{});
    comp.assign(n+1,-1);
    vis.assign(n+1,0);
    stk.clear();
    edges.clear(); // wth
    fr(i,m){
        int u,v; cin>>u>>v;
        if(u==v) continue;
        edges.emplace_back(u,v);
        adj[u].pb(v);
        Radj[v].pb(u);
    }
    rep(i,1,n) if(!vis[i])
    dfs(i);
    vis.assign(n+1,0);
    int id=1;
    reverse(all(stk));
    for(auto& i: stk) if(!vis[i]){
        dfs2(i,id);
        ++id;
    }
    // debug(comp);
    if(id==2) print("No");
    tree.assign(id,{});
    vi out(id,0);
    for(auto& [u,v]: edges){
        if(comp[u]!=comp[v]){
            tree[comp[u]].pb(comp[v]);
            out[comp[u]]++;
        }
    }
    int zero = -1;
    rep(i,1,id-1){
        if(out[i]==0){
            zero = i;
            break;
        }
    }
    if(zero==-1) print("No");
    vi jury,cat;
    rep(i,1,n){
        if(comp[i]==zero) jury.pb(i);
        else cat.pb(i);
    }
    if(jury.empty() or cat.empty()) print("No");
    cout<<"Yes"<<'\n';
    cout<<sz(jury)<<" "<<sz(cat)<<'\n';
    for(auto& it: jury) cout<<it<<" "; cout<<'\n';
    for(auto& it: cat) cout<<it<<" "; cout<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}