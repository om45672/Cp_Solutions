#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;

#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)

const int MAXN = 500005;

int head_edge[MAXN], to_edge[MAXN << 1], nxt_edge[MAXN << 1];
int edge_cnt = 0;

inline void addEdge(int u, int v) {
    to_edge[++edge_cnt] = v;
    nxt_edge[edge_cnt] = head_edge[u];
    head_edge[u] = edge_cnt;
    
    to_edge[++edge_cnt] = u;
    nxt_edge[edge_cnt] = head_edge[v];
    head_edge[v] = edge_cnt;
}

// 2. HLD Arrays
int parent_node[MAXN], depth[MAXN], heavy[MAXN], head_hld[MAXN], pos[MAXN], sz_node[MAXN];
int curPos = 0, n;

// 3. SegTree Arrays (Strictly 32-bit integers)
int tree_arr[MAXN << 2], lazy[MAXN << 2];

// ================= SEGMENT TREE =================
void build_st(int node, int l, int r) {
    lazy[node] = -1;
    tree_arr[node] = 0;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build_st(node << 1, l, mid);
    build_st((node << 1) | 1, mid + 1, r);
}

inline void push(int node, int l, int r) {
    if(lazy[node] == -1 || l == r) return;
    
    int lc = node << 1;
    int rc = lc | 1;
    int val = lazy[node];
    
    tree_arr[lc] = val;
    lazy[lc] = val;
    
    tree_arr[rc] = val;
    lazy[rc] = val;
    
    lazy[node] = -1;
}

void range_assign(int ql, int qr, int val, int node, int l, int r) {
    if(qr < l || r < ql) return;
    
    if(ql <= l && r <= qr) {
        tree_arr[node] = val;
        lazy[node] = val;
        return;
    }
    
    push(node, l, r);
    int mid = (l + r) >> 1;
    int lc = node << 1;
    int rc = lc | 1;
    
    range_assign(ql, qr, val, lc, l, mid);
    range_assign(ql, qr, val, rc, mid + 1, r);
}

int point_query(int idx, int node, int l, int r) {
    if(l == r) return tree_arr[node];
    
    push(node, l, r);
    int mid = (l + r) >> 1;
    
    if(idx <= mid) return point_query(idx, node << 1, l, mid);
    return point_query(idx, (node << 1) | 1, mid + 1, r);
}

// ================= HLD LOGIC =================
int dfs(int u, int p) {
    parent_node[u] = p;
    depth[u] = depth[p] + 1;
    sz_node[u] = 1;
    int maxSub = 0;
    heavy[u] = -1; 
    
    for (int e = head_edge[u]; e; e = nxt_edge[e]) {
        int v = to_edge[e];
        if (v != p) {
            int sub = dfs(v, u);
            sz_node[u] += sub;
            if (sub > maxSub) {
                maxSub = sub;
                heavy[u] = v;
            }
        }
    }
    return sz_node[u];
}

void decompose(int u, int h) {
    head_hld[u] = h;
    pos[u] = curPos++;
    
    if (heavy[u] != -1)
        decompose(heavy[u], h);
        
    for (int e = head_edge[u]; e; e = nxt_edge[e]) {
        int v = to_edge[e];
        if (v != parent_node[u] && v != heavy[u])
            decompose(v, v);
    }
}

inline void update_path(int u, int v, int val) {
    while(head_hld[u] != head_hld[v]) {
        if(depth[head_hld[u]] < depth[head_hld[v]]) swap(u, v);
        range_assign(pos[head_hld[u]], pos[u], val, 1, 0, n - 1);
        u = parent_node[head_hld[u]];
    }
    if(depth[u] > depth[v]) swap(u, v);
    range_assign(pos[u], pos[v], val, 1, 0, n - 1);
}

inline void update_subtree(int u, int val) {
    range_assign(pos[u], pos[u] + sz_node[u] - 1, val, 1, 0, n - 1);
}

inline int query_node(int node) {
    return point_query(pos[node], 1, 0, n - 1);
}

// ================= MAIN =================
void solve() {
    cin >> n;
    
    for(int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        addEdge(u, v);
    }
    
    dfs(0, 0);
    decompose(0, 0);
    build_st(1, 0, n - 1);
    
    int q;
    cin >> q;
    while(q--) {
        int t, v;
        cin >> t >> v;
        --v;
        if(t == 1) {
            update_subtree(v, 1);
        } else if(t == 2) {
            update_path(0, v, 0);
        } else {
            cout << query_node(v) << '\n';
        }
    }
}

int main() {
    OmPatel();
    solve();
    return 0;
}