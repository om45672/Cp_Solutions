#include<bits/stdc++.h>
using namespace std;
#define int int64_t

// Warning: LCA uses nearly 170 MB for N = 500,000. If low on memory use memory_rmq_lca.cc or block_rmq_lca.cc instead.
template<typename T, bool maximum_mode = false>
struct RMQ {
    static int highest_bit(unsigned x) {
        return x == 0 ? -1 : 31 - __builtin_clz(x);
    }

    int n = 0;
    vector<T> values;
    vector<vector<int>> range_low;

    RMQ(const vector<T> &_values = {}) {
        if (!_values.empty())
            build(_values);
    }

    int better_index(int a, int b) const {
        return (maximum_mode ? values[b] < values[a] : values[a] < values[b]) ? a : b;
    }

    void build(const vector<T> &_values) {
        values = _values;
        n = int(values.size());
        int levels = highest_bit(n) + 1;
        range_low.resize(levels);

        for (int k = 0; k < levels; k++)
            range_low[k].resize(n - (1 << k) + 1);

        for (int i = 0; i < n; i++)
            range_low[0][i] = i;

        for (int k = 1; k < levels; k++)
            for (int i = 0; i <= n - (1 << k); i++)
                range_low[k][i] = better_index(range_low[k - 1][i], range_low[k - 1][i + (1 << (k - 1))]);
    }

    int query_index(int a, int b) const {
        assert(0 <= a && a < b && b <= n);
        int level = highest_bit(b - a);
        return better_index(range_low[level][a], range_low[level][b - (1 << level)]);
    }

    T query_value(int a, int b) const {
        return values[query_index(a, b)];
    }
};

struct LCA {
    int n = 0;
    vector<vector<int>> adj;
    vector<int> parent, depth, subtree_size;
    vector<int> euler, first_occurrence;
    vector<int> tour_start, tour_end;
    vector<int> tour_list;
    vector<int> heavy_root;
    vector<int> heavy_root_depth, heavy_root_parent;
    RMQ<int> rmq;
    bool built = false;

    LCA(int _n = 0) { init(_n); }
    LCA(const vector<vector<int>> &_adj) { init(_adj); }

    void init(int _n) {
        n = _n;
        adj.assign(n, {});
        parent.resize(n);
        depth.resize(n);
        subtree_size.resize(n);
        first_occurrence.resize(n);
        tour_start.resize(n);
        tour_end.resize(n);
        tour_list.resize(n);
        heavy_root.resize(n);
        built = false;
    }

    void init(const vector<vector<int>> &_adj) {
        init(int(_adj.size()));
        adj = _adj;
    }

    void add_edge(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void dfs(int node, int par) {
        parent[node] = par;
        depth[node] = par < 0 ? 0 : depth[par] + 1;
        subtree_size[node] = 1;
        adj[node].erase(remove(adj[node].begin(), adj[node].end(), par), adj[node].end());
        for (int child : adj[node]) {
            dfs(child, node);
            subtree_size[node] += subtree_size[child];
        }
        sort(adj[node].begin(), adj[node].end(), [&](int a, int b) { return subtree_size[a] > subtree_size[b]; });
    }

    int tour;

    void tour_dfs(int node, bool heavy) {
        heavy_root[node] = heavy ? heavy_root[parent[node]] : node;
        first_occurrence[node] = int(euler.size());
        euler.push_back(node);
        tour_list[tour] = node;
        tour_start[node] = tour++;
        bool heavy_child = true;
        for (int child : adj[node]) {
            tour_dfs(child, heavy_child);
            euler.push_back(node);
            heavy_child = false;
        }
        tour_end[node] = tour;
    }

    void build(const vector<int> &roots = {}, bool build_rmq = true) {
        depth.assign(n, -1);
        for (int root : roots) if (depth[root] < 0) dfs(root, -1);
        for (int i = 0; i < n; i++) if (depth[i] < 0) dfs(i, -1);
        tour = 0;
        euler.clear();
        euler.reserve(2 * n);
        for (int i = 0; i < n; i++) if (parent[i] < 0) {
            tour_dfs(i, false);
            euler.push_back(-1);
        }
        assert(int(euler.size()) == 2 * n);
        vector<int> euler_depth;
        euler_depth.reserve(euler.size());
        for (int node : euler) euler_depth.push_back(node < 0 ? node : depth[node]);
        if (build_rmq) rmq.build(euler_depth);
        euler_depth.clear();
        heavy_root_depth.resize(n);
        heavy_root_parent.resize(n);
        for (int i = 0; i < n; i++) {
            heavy_root_depth[i] = depth[heavy_root[i]];
            heavy_root_parent[i] = parent[heavy_root[i]];
        }
        built = true;
    }

    int get_lca(int a, int b) const {
        a = first_occurrence[a];
        b = first_occurrence[b];
        if (a > b) swap(a, b);
        return euler[rmq.query_index(a, b + 1)];
    }

    int get_dist(int a, int b) const {
        return depth[a] + depth[b] - 2 * depth[get_lca(a, b)];
    }

    int get_kth_ancestor(int a, int k) const {
        if (k > depth[a]) return -1;
        int goal = depth[a] - k;
        while (heavy_root_depth[a] > goal) a = heavy_root_parent[a];
        return tour_list[tour_start[a] - (depth[a] - goal)];
    }

    int get_kth_node_on_path(int a, int b, int k) const {
        int anc = get_lca(a, b);
        int first_half = depth[a] - depth[anc];
        int second_half = depth[b] - depth[anc];
        if (k < 0 || k > first_half + second_half) return -1;
        if (k < first_half) return get_kth_ancestor(a, k);
        else return get_kth_ancestor(b, first_half + second_half - k);
    }
};

void solve(){
    int n,k; cin>>n>>k;
    LCA  lca(n);
    for(int i=1;i<n;++i){
        int u,v; cin>>u>>v;
        --u;--v;
        lca.add_edge(u,v);
    }
    lca.build();
    int ans = n;
    for(int i=1;i<n;++i){
        if(lca.subtree_size[i]>=k)
            ans+=n-lca.subtree_size[i];
        if(n-lca.subtree_size[i]>=k)
            ans+=lca.subtree_size[i];
    }
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}