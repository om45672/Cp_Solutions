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
struct Lazy{
    int n;
    vi seg,lazy;
    Lazy(){}
    Lazy(vi& a){
        n = sz(a);
        seg.assign(4*n,0);
        lazy.assign(4*n,0);
        build(1,0,n-1,a);
    }
    void pull(int node){
        seg[node] = seg[2*node]+seg[2*node+1];
    }
    void push(int node,int l,int r){
        if(lazy[node]==0 or l==r) return ;
        int mid = (l+r)>>1;
        seg[2*node] += (mid-l+1)*lazy[node];
        seg[2*node+1] += (r-mid)*lazy[node];
        lazy[2*node] += lazy[node];
        lazy[2*node+1] += lazy[node];
        lazy[node] = 0;
    }
    void build(int node,int l,int r,vi& a){
        if(l==r){
            seg[node] = a[l];
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        pull(node);
    }
    void update(int node,int l,int r,int ql,int qr,int val){
        if(l>qr or r<ql) return ;
        if(l>=ql and r<=qr){
            seg[node] += (r-l+1)*val;
            lazy[node] += val;
            return ;
        }
        push(node,l,r);
        int mid = (l+r)>>1;
        update(2*node,l,mid,ql,qr,val);
        update(2*node+1,mid+1,r,ql,qr,val);
        pull(node);
    }
    int query(int node,int l,int r,int pos){
        if(l==r) return seg[node];
        push(node,l,r);
        int mid = (l+r)>>1;
        if(pos<=mid) return query(2*node,l,mid,pos);
        return query(2*node+1,mid+1,r,pos);
    }
};
int n,m;
vi a,in,out,euler,depth;
int timer;
vector<vi> adj;
void dfs(int node = 0,int par = -1,int d = 0){
    depth[node] = d;
    in[node] = timer;
    euler[timer++] = node;
    for(auto& it: adj[node]){
        if(it==par) continue;
        dfs(it,node,d^1);
    }
    out[node] = timer-1;
}
// Main Function
void solve() {
    cin>>n>>m;
    a.resize(n);
    fr(i,n) cin>>a[i];
    vi b(n,0);
    adj.assign(n,{});
    in.assign(n,0);
    out.assign(n,0);
    depth.assign(n,0);
    timer = 0;
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    euler.assign(n,0);
    dfs();
    Lazy even(b),odd(b);
    fr(i,m){
        int t; cin>>t;
        if(t&1){
            int x,val; cin>>x>>val;
            --x;
            if(depth[x]==0){
                even.update(1,0,n-1,in[x],out[x],val);
                odd.update(1,0,n-1,in[x],out[x],-val);
            }
            else{
                even.update(1,0,n-1,in[x],out[x],-val);
                odd.update(1,0,n-1,in[x],out[x],val);
            }
        }
        else{
            int x; cin>>x; --x;
            int ans = a[x];
            if(depth[x]==0) ans += even.query(1,0,n-1,in[x]);
            else ans += odd.query(1,0,n-1,in[x]);
            cout<<ans<<endl;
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
