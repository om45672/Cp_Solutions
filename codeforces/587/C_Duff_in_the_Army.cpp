#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
// #define int long long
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
// 1e5*600?? works??
struct Node{
    int val[10];
    int sz;
    Node(){
        sz = 0;
    }
    void push(int x){
        if(sz<10) val[sz++]=x;
    }
};
const int N = 100'000+5;
const int K = 10;
int n,m,q; 
vi adj[N],base[N];
Node seg[4*N];
int par[N],depth[N],heavy[N],head[N],pos[N],sz[N];
int inv[N];
int curr = 1;
Node merge(const Node& L,const Node& R){
    Node res;
    int i=0,j=0;
    while(res.sz<K and (i<L.sz or j<R.sz)){
        if(j==R.sz or (i<L.sz and L.val[i]<R.val[j])){
            res.val[res.sz++] = L.val[i++];
        }
        else res.val[res.sz++] = R.val[j++];
    }
    return res;
}
int dfs(int u=1,int p=0){
    par[u] = p;
    sz[u] = 1;
    depth[u]=(p==0?0:depth[p]+1);
    heavy[u]=-1;
    int mx = 0;
    for(auto& v: adj[u]){
        if(v==p) continue;
        int s = dfs(v,u);
        if(s>mx) mx = s,heavy[u]=v;
        sz[u]+=s;
    }
    return sz[u];
}
void decompose(int u=1,int h=1){
    head[u] = h;
    pos[u] = curr;
    inv[curr++] = u;
    if(heavy[u]!=-1) decompose(heavy[u],h);
    for(auto& v: adj[u]){
        if(v==par[u] or v==heavy[u]) continue;
        decompose(v,v);
    }
}
void build(int node,int l,int r){
    if(l==r){
        int u = inv[l];
        seg[node].sz = 0;
        for(auto& it: base[u]) seg[node].push(it);
        return ;
    }
    int mid = (l+r)>>1;
    build(2*node,l,mid);
    build(2*node+1,mid+1,r);
    seg[node] = merge(seg[2*node],seg[2*node+1]);
}
Node query(int node,int l,int r,int ql,int qr){
    if(l>qr or r<ql) return Node();
    if(l>=ql and r<=qr) return seg[node];
    int mid = (l+r)>>1;
    return merge(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
}
Node path_query(int u,int v){
    Node res;
    while(head[u]!=head[v]){
        if(depth[head[u]]<depth[head[v]]) swap(u,v);
        res = merge(res,query(1,1,n,pos[head[u]],pos[u]));
        u = par[head[u]];
    }
    return res = merge(res,query(1,1,n,min(pos[u],pos[v]),max(pos[u],pos[v])));
}
// Main Function
void solve() {
    cin>>n>>m>>q;
    fr(i,n-1){
        int u,v; cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    rep(i,1,m){
        int c; cin>>c;
        if(base[c].size()<K) base[c].pb(i);
    }
    dfs(); decompose();
    build(1,1,n);
    while(q--){
        int u,v,a; cin>>u>>v>>a;
        Node ans = path_query(u,v);
        int k = min(ans.sz,a);
        cout<<k;
        fr(i,k) cout<<" "<<ans.val[i]; cout<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
   while (_-- > 0) solve();
    return 0;
}