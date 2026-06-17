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
struct Lazy{
    int n;
    vi seg, lazy;
    Lazy(vi& arr){
        n = sz(arr)-1;
        seg.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
        build(1, 1, n, arr);
    }
    void build(int node,int l,int r,vi& arr){
        if(l==r)
            return seg[node] = arr[l], void();
        int mid = (l + r) >> 1;
        build(2*node, l, mid, arr);
        build(2 * node + 1, mid + 1, r, arr);
        seg[node] = seg[2 * node] | seg[2 * node + 1];
    }
    void apply(int node,int l,int r,int val){
        seg[node] = lazy[node] = val;
    }
    void push(int node,int l,int r){
        if(l==r or !lazy[node])
            return;
        int mid = (l + r) >> 1;
        if(lazy[node]){
            apply(2 * node, l, mid, lazy[node]);
            apply(2 * node + 1, mid + 1, r, lazy[node]);
            lazy[node] = 0;
        }
    }
    void update(int node,int l,int r,int ql,int qr,int val){
        if(l>qr or r<ql)
            return;
        if(l>=ql and r<=qr){
            apply(node, l, r, val);
            return;
        }
        push(node, l, r);
        int mid = (l+r) >> 1;
        update(2 * node, l, mid, ql, qr, val);
        update(2 * node + 1, mid + 1, r, ql, qr, val);
        seg[node] = seg[2 * node] | seg[2 * node + 1];
    }
    int query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql)
            return 0;
        if(l>=ql and r<=qr)
            return seg[node];
        push(node, l, r);
        int mid = (l + r) >> 1;
        return query(2 * node, l, mid, ql, qr) | query(2 * node + 1, mid + 1, r, ql, qr);
    }
};
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    vi c(n);
    fr(i, n) cin >> c[i];
    vector<vi> adj(n + 1);
    fr(i,n-1){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    vi tin(n + 1, 0), tout(n + 1, 0);
    int timer = 0;
    vi euler(n+1);
    auto dfs = [&](this auto&& dfs,int node=1,int par=0)->void{
        tin[node] = ++timer;
        euler[timer] = (1LL << (c[node - 1] - 1));
        for(auto& it: adj[node]){
            if(it==par)
                continue;
            dfs(it, node);
        }
        tout[node] = timer;
    };
    dfs();
    Lazy st(euler);
    fr(i,m){
        int t;
        cin >> t;
        if(t&1){
            int v, c;
            cin >> v >> c;
            st.update(1, 1, n, tin[v], tout[v], 1LL<<(c-1));
        } else{
            int v;
            cin >> v;
            int mask = st.query(1, 1, n, tin[v], tout[v]);
            cout << __builtin_popcountll(mask) << '\n';
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}