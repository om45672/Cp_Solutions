#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define fastio() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)

void dfs(vector<vector<int>>& adj, int node, int parent, int color, int& black, int& white) {
    if (color) white++;
    else black++;

    for (int child : adj[node]) {
        if (child != parent)
            dfs(adj, child, node, color ^ 1, black, white);
    }
}

void solve() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v; cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    int black = 0, white = 0;
    dfs(adj, 1, -1, 0, black, white);

    long long ans = 1LL * black * white - (n - 1);
    cout<<ans<<endl;
}

int main() {
    fastio();
    solve();  
    return 0;
}
