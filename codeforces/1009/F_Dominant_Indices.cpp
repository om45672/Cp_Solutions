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
using vi = vector<int>;
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)

// Global Variables
// O(n*sqrt(n)*log(n))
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

vi in, out, euler, depth;
vector<vi> adj;
int timer;
int n;

struct Node {
    int id, l, r;
    long long order;
};

pii tree[4000005]; 

void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        tree[node].first += val;
        tree[node].second = -start;
        return;
    }
    int mid = (start + end) / 2;
    if (idx <= mid) update(2 * node, start, mid, idx, val);
    else update(2 * node + 1, mid + 1, end, idx, val);
    
    tree[node] = max(tree[2 * node], tree[2 * node + 1]);
}

void dfs(int node = 0, int par = -1, int d = 0) {
    depth[node] = d;
    in[node] = timer;
    euler[timer++] = node;
    for (auto& it : adj[node]) {
        if (it == par) continue;
        dfs(it, node, d + 1);
    }
    out[node] = timer - 1;
}

void add(int u) {
    update(1, 0, n, depth[u], 1);
}

void remove(int u) {
    update(1, 0, n, depth[u], -1);
}

void solve() {
    cin >> n;
    adj.assign(n, {});
    fr(i, n - 1) {
        int u, v; cin >> u >> v;
        --u, --v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    
    in.assign(n, 0);
    out.assign(n, 0);
    euler.assign(n, 0);
    depth.assign(n, 0);
    timer = 0;
    fr(i, 4 * n + 1) tree[i] = {0, 0};
    dfs();
    vector<Node> query(n);
    fr(i, n) {
        query[i].id = i;
        query[i].l = in[i];
        query[i].r = out[i];
        query[i].order = hilbertOrder(in[i], out[i]);
    }
    
    sort(all(query), [&](const Node& x, const Node& y) {
        return x.order < y.order;
    });

    vi ans(n);
    int cur_l = 0;
    int cur_r = -1;
    
    for (const auto& q : query) {
        while (cur_l > q.l) add(euler[--cur_l]);
        while (cur_r < q.r) add(euler[++cur_r]);
        while (cur_l < q.l) remove(euler[cur_l++]);
        while (cur_r > q.r) remove(euler[cur_r--]);

        int res = -tree[1].second;
        ans[q.id] = res - depth[q.id];
    }
    fr(i,n) cout<<ans[i]<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}