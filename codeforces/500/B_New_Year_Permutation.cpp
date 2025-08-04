#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (int &x : p) cin >> x;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n; ++i) {
        string row;
        cin >> row;
        for (int j = 0; j < n; ++j) {
            if (row[j] == '1') {
                adj[i].push_back(j);
            }
        }
    }
    vector<bool> vis(n, false);
    function<void(int, vector<int>&)> dfs = [&](int u, vector<int>& comp) {
        vis[u] = true;
        comp.push_back(u);
        for (int v : adj[u]) {
            if (!vis[v]) dfs(v, comp);
        }
    };

    for (int i = 0; i < n; ++i) {
        if (!vis[i]) {
            vector<int> comp;
            dfs(i, comp);
            vector<int> vals;
            for (int idx : comp) vals.push_back(p[idx]);
            sort(comp.begin(), comp.end());
            sort(vals.begin(), vals.end());
            for (int j = 0; j < comp.size(); ++j) {
                p[comp[j]] = vals[j];
            }
        }
    }

    for (int x : p) cout << x << " "; cout<<endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int _ = 1;
    while (_--) solve();
    return 0;
}
