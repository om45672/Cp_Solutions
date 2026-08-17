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
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
const int N = 100005;
vi adj[N];
vector<pii> seg[4*N];
void add(int node,int l,int r,int ql,int qr,pii edge){
    if(l>qr or r<ql) return ;
    if(l>=ql and r<=qr){
        seg[node].pb(edge);
        return ;
    }
    int mid = (l+r)>>1;
    add(2*node,l,mid,ql,qr,edge);
    add(2*node+1,mid+1,r,ql,qr,edge);
}
struct DSU{
    vi par,sz,xr;
    stack<pair<int&,int>> st;
    int is_bipart = 1;
    DSU(int n): par(n),sz(n,1),xr(n,0){
        iota(all(par),0);
    }
    pii find(int x){
        if(par[x]==x) return {x,0};
        auto [root,p] = find(par[x]);
        return {root,xr[x]^p};
    }
    bool add(int u,int v){
        auto [ru,xu] = find(u);
        auto [rv,xv] = find(v);
        st.emplace(is_bipart,is_bipart);
        if(ru==rv) return is_bipart = (xu^xv)==1;
        if(sz[ru]<sz[rv]){
            swap(ru,rv);
            swap(xu,xv);
        }
        st.emplace(par[rv],par[rv]);
        st.emplace(sz[ru],sz[ru]);
        st.emplace(xr[rv],xr[rv]);
        par[rv] = ru;
        sz[ru]+=sz[rv];
        xr[rv] = xu^xv^1; // colu ^ colv = 1
        return is_bipart = 1;
    }
    int snap(){
        return st.size();
    }
    void rollback(int snap){
        while(st.size()>snap){
            st.top().ff = st.top().ss;
            st.pop();
        }
    }
};
void dfs(int node,int l,int r,DSU& dsu){
    int snap = dsu.snap();
    for(auto& [x,y]: seg[node]){
        if(dsu.is_bipart){
            dsu.is_bipart = dsu.add(x,y);
        }
    }
    if(l==r){
        dsu.is_bipart?yes:no;
        dsu.rollback(snap);
        return ;
    }
    int mid = (l+r)>>1;
    dfs(2*node,l,mid,dsu);
    dfs(2*node+1,mid+1,r,dsu);
    dsu.rollback(snap);
};
int n,q;
// Main Function
void solve() {
    cin>>n>>q;
    DSU dsu(N);
    map<pii,int> vis;
    rep(i,1,q){
        int x,y; cin>>x>>y;
        if(x>y) swap(x,y);
        pii edge = {x,y};
        if(vis.count(edge)){
            add(1,1,q,vis[edge],i-1,edge);
            vis.erase(edge);
        } else {
            vis[edge] = i;
        }
    }
    for(auto& [edge,s]: vis) add(1,1,q,s,q,edge);
    if(q) dfs(1,1,q,dsu);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}