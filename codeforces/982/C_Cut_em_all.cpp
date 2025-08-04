#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

// Aliases
using vi = vector<int>;
using vvi = vector<vi>;

// Constants
const int MOD = 1e9 + 7;

void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

int removable_edges = 0;

int dfs(int u, int parent, const vvi& adj) {
    int subtree_size = 1;
    for (int v : adj[u]) {
        if (v != parent) {
            int child_size = dfs(v, u, adj);
            if (child_size % 2 == 0) {
                removable_edges++; // we can remove edge u-v
            } else {
                subtree_size += child_size;
            }
        }
    }
    return subtree_size;
}

void solve() {
    int n;
    cin >> n;

    if (n % 2 == 1) {
        cout << -1 <<endl;
        return;
    }

    vector<vi> adj(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(1, 0, adj);
    cout << removable_edges <<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}
