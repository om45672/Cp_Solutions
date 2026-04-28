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

struct DSU{
    vi par;
    int comp;
    DSU(int n){
        par.resize(n);
        iota(all(par), 0);
        comp = n;
    }
    int find(int x){
        return x == par[x] ? x : par[x] = find(par[x]);
    }
    bool unite(int u,int v){
        u = find(u), v = find(v);
        if(u!=v){
            par[u] = v;
            comp--;
            return 1;
        }
        return 0;
    }
};

struct RollbackDSU{
    vi par, sz;
    vector<pii> hist;
    RollbackDSU(int n){
        par.resize(n + 1);
        sz.resize(n + 1, 1);
        iota(all(par), 0);
    }
    int find(int x){
        if(x==par[x])
            return x;
        return find(par[x]);
    }
    bool unite(int u,int v){
        u = find(u), v = find(v);
        if(u==v)
            return 0;
        if(sz[u]<sz[v])
            swap(u, v);
        par[v] = u;
        sz[u] += sz[v];
        hist.pb({v, u});
        return 1;
    }
    void rollback(int snap){
        while(sz(hist)>snap){
            auto [child, pp] = hist.back();
            hist.pop_back();
            sz[pp] -= sz[child];
            par[child] = child;
        }
    }
    int get_state(){
        return sz(hist);
    }
};

struct E{
    int u, v, w;
};
int W,total_cost,finish;
vector<vector<pii>> tree;
vi seen, active;
void add(int node,int l,int r,int ql,int qr,int u,int v){
    if(ql>r or qr<l)
        return;
    if(l>=ql and r<=qr)
        return tree[node].pb({u, v}), void();
    int mid = (l + r) >> 1;
    add(2 * node, l, mid, ql, qr, u, v);
    add(2 * node + 1, mid + 1, r, ql, qr, u, v);
}

void dfs(int node,int l,int r,RollbackDSU& rb_dsu,DSU& mst_dsu,const vi& c){
    if(finish)
        return;
    int state = rb_dsu.get_state();
    for(auto& it: tree[node]){
        rb_dsu.unite(it.ff, it.ss);
    }
    if(l==r){
        int k = l;
        fr(i,sz(c)){
            int root = rb_dsu.find(c[i]);
            if(seen[root]==-1){
                seen[root] = i;
                active.pb(root);
            } else{
                int first_idx = seen[root];
                if(mst_dsu.unite(first_idx,i)){
                    total_cost += k;
                    if(mst_dsu.comp==1){
                        finish = 1;
                        break;
                    }
                }
            }
        }
        for(auto& it: active)
            seen[it] = -1;
        active.clear();
    } else{
        int mid = (l + r) >> 1;
        dfs(2 * node, l, mid, rb_dsu, mst_dsu, c);
        dfs(2 * node + 1, mid + 1, r, rb_dsu, mst_dsu, c);
    }
    rb_dsu.rollback(state);
}

// Main Function
void solve() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<E> edges(m);
    DSU dsu(n + 1);
    vi wt;
    fr(i,m){
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        dsu.unite(edges[i].u, edges[i].v);
        wt.pb(edges[i].w);
    }
    vi c(q);
    fr(i, q) cin >> c[i];
    int root = dsu.find(c[0]);
    rep(i,1,q-1){
        if(dsu.find(c[i])!=root)
            print(-1);
    }
    if(q<=1)
        print(0);
    sort(all(wt));
    int mex = 0;
    for(auto& it: wt){
        if(it==mex)
            mex++;
    }
    W = mex;
    tree.assign(4 * (W + 1), vector<pii>());
    fr(i,m){
        int u = edges[i].u, v = edges[i].v, w = edges[i].w;
        if(w>W)
            add(1, 0, W, 0, W, u, v);
        else{
            if(w-1>=0)
                add(1, 0, W, 0, w - 1, u, v);
            if(w+1<=W)
                add(1, 0, W, w + 1, W, u, v);
        }
    }
    RollbackDSU rb_dsu(n);
    DSU mst_dsu(q);
    seen.assign(n + 1, -1);
    total_cost = 0;
    finish = false;
    dfs(1, 0, W, rb_dsu, mst_dsu, c);
    print(total_cost);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}