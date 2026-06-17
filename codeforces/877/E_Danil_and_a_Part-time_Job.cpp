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
struct Tree {
    int n, LOG;
    vector<vector<pair<int,int>>> g;

    vector<int> parent, depth, sz, heavy;
    vector<vector<int>> up;
    vector<int> head, pos;
    vector<int> tin, tout;
    vector<long long> distRoot;
    int timer = 0;

    Tree(const vector<vector<int>>& adj, int root = 0) {
        n = adj.size();
        LOG = __lg(n) + 1;

        g.assign(n, {});
        for(int u = 0; u < n; u++)
            for(int v : adj[u])
                g[u].push_back({v, 1});

        init(root);
    }

    Tree(const vector<vector<pair<int,int>>>& adj, int root, int weighted) {
        n = adj.size();
        LOG = __lg(n) + 1;
        g = adj;
        init(root);
    }

    void init(int root) {
        parent.assign(n, -1);
        depth.assign(n, 0);
        sz.assign(n, 0);
        heavy.assign(n, -1);
        up.assign(LOG, vector<int>(n));
        head.assign(n, 0);
        pos.assign(n, 0);
        tin.assign(n, 0);
        tout.assign(n, 0);
        distRoot.assign(n, 0);

        dfs1(root, -1);
        dfs2(root, root);
    }

    void dfs1(int u, int p) {
        parent[u] = p;
        up[0][u] = (p == -1 ? u : p);

        for(int i = 1; i < LOG; i++)
            up[i][u] = up[i-1][ up[i-1][u] ];

        sz[u] = 1;
        heavy[u] = -1;

        int mx = 0;

        for(auto [v, w] : g[u]) {
            if(v == p) continue;
            depth[v] = depth[u] + 1;
            distRoot[v] = distRoot[u] + w;
            dfs1(v, u);
            sz[u] += sz[v];
            if(sz[v] > mx) {
                mx = sz[v];
                heavy[u] = v;
            }
        }
    }

    void dfs2(int u, int h) {
        head[u] = h;
        pos[u] = timer;
        tin[u] = timer++;

        if(heavy[u] != -1)
            dfs2(heavy[u], h);

        for(auto [v, w] : g[u]) {
            if(v == parent[u] || v == heavy[u]) continue;
            dfs2(v, v);
        }

        tout[u] = timer;
    }

    int lca(int a, int b) {
        if(depth[a] < depth[b])
            swap(a, b);

        int diff = depth[a] - depth[b];
        for(int i = 0; i < LOG; i++)
            if(diff & (1 << i))
                a = up[i][a];

        if(a == b) return a;

        for(int i = LOG - 1; i >= 0; i--) {
            if(up[i][a] != up[i][b]) {
                a = up[i][a];
                b = up[i][b];
            }
        }

        return parent[a];
    }

    long long dist(int a, int b) {
        int c = lca(a, b);
        return distRoot[a] + distRoot[b] - 2LL * distRoot[c];
    }

    bool is_ancestor(int u, int v) {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    }

    int kth_ancestor(int u, int k) {
        for(int i = 0; i < LOG; i++)
            if(k & (1 << i))
                u = up[i][u];
        return u;
    }

    template <typename OP>
    void path_query(int u, int v, OP op) {
        while(head[u] != head[v]) {
            if(depth[head[u]] < depth[head[v]])
                swap(u, v);
            op(pos[head[u]], pos[u]);
            u = parent[head[u]];
        }
        if(depth[u] > depth[v]) swap(u, v);
        op(pos[u], pos[v]);
    }

    pair<int,int> subtree(int u) {
        return {tin[u], tout[u] - 1};
    }
};
struct SegTree {
    int n;
    vector<int> seg, lazy;

    SegTree(int N) {
        n = N;
        seg.assign(4 * n + 5, 0);
        lazy.assign(4 * n + 5, 0);
    }

    void build(int idx, int l, int r, vector<int>& a) {
        if(l == r) {
            seg[idx] = a[l];
            return;
        }

        int mid = (l + r) >> 1;

        build(idx << 1, l, mid, a);
        build(idx << 1 | 1, mid + 1, r, a);

        seg[idx] = seg[idx << 1] + seg[idx << 1 | 1];
    }

    void apply(int idx, int l, int r) {
        seg[idx] = (r - l + 1) - seg[idx];
        lazy[idx] ^= 1;
    }

    void push(int idx, int l, int r) {
        if(!lazy[idx]) return;

        int mid = (l + r) >> 1;

        apply(idx << 1, l, mid);
        apply(idx << 1 | 1, mid + 1, r);

        lazy[idx] = 0;
    }

    void update(int idx, int l, int r, int ql, int qr) {
        if(qr < l || r < ql) return;

        if(ql <= l && r <= qr) {
            apply(idx, l, r);
            return;
        }

        push(idx, l, r);

        int mid = (l + r) >> 1;

        update(idx << 1, l, mid, ql, qr);
        update(idx << 1 | 1, mid + 1, r, ql, qr);

        seg[idx] = seg[idx << 1] + seg[idx << 1 | 1];
    }

    int query(int idx, int l, int r, int ql, int qr) {
        if(qr < l || r < ql) return 0;

        if(ql <= l && r <= qr)
            return seg[idx];

        push(idx, l, r);

        int mid = (l + r) >> 1;

        return query(idx << 1, l, mid, ql, qr)
             + query(idx << 1 | 1, mid + 1, r, ql, qr);
    }
};
// Main Function
void solve() {
    int n;
    cin >> n;
    vector<vi> adj(n);
    rep(i,1,n-1){
        int p;
        cin >> p;
        --p;
        adj[p].pb(i);
        adj[i].pb(p);
    }
    vi light(n);
    fr(i, n) cin >> light[i];
    Tree t(adj, 0);
    vi euler(n);
    fr(i, n) euler[t.tin[i]] = light[i];
    SegTree st(n);
    st.build(1, 0, n - 1, euler);
    int q;
    cin >> q;
    while(q--){
        string op;
        int v;
        cin >> op >> v;--v;
        auto [L, R] = t.subtree(v);
        if(op=="pow")
            st.update(1, 0, n - 1, L, R);
        else
            cout << st.query(1, 0, n - 1, L, R) << '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}