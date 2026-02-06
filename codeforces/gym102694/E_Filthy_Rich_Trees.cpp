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
using vd = vector<double>;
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
const double LIM = 1e9;
const double LOG_LIM = log(1e9);
int n,q; 
vector<vi> adj;
vi tin,tout;
int timer = 0;
void dfs(int u,int p){
    tin[u] = ++timer;
    for(auto& it: adj[u]){
        if(it==p) continue;
        dfs(it,u);
    }
    tout[u] = timer;
}
struct SegTree{
    int n;
    vd st;
    SegTree(int n):n(n){
        st.assign(4*n+4,0.0);
    }
    void update(int node,int l,int r,int pos,double val){
        if(l==r){
            st[node] = val;
            return ;
        }
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*node,l,mid,pos,val);
        else update(2*node+1,mid+1,r,pos,val);
        st[node] = st[2*node]+st[2*node+1];
    }
    double query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return 0.0;
        if(l>=ql and r<=qr) return st[node];
        int mid = (l+r)>>1;
        return query(2*node,l,mid,ql,qr)+query(2*node+1,mid+1,r,ql,qr);
    }
};
// Main Function
void solve() {
    cin>>n;
    adj.resize(n+1);
    fr(i,n-1){
        int u,v; cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    tin.resize(n+1);
    tout.resize(n+1);
    dfs(1,0);
    SegTree st(n);
    cin>>q;
    cout<<fixed<<setprecision(10);
    while(q--){
        int t,x,y;
        cin>>t>>x>>y;
        if(t&1){
            double val = log((double)y);
            st.update(1,1,n,tin[x],val);
        }
        else{
            double sx = st.query(1,1,n,tin[x],tout[x]);
            double sy = st.query(1,1,n,tin[y],tout[y]);
            double diff = (sx-sy);
            if(diff>=LOG_LIM) cout<<LIM<<endl;
            else cout<<exp(diff)<<endl;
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