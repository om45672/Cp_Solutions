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
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global

// Main Fuction
void solve() {
    int n, m;
    cin >> n >> m;
    vector<vi> adj(n);
    fr(i, m) {
        int u, v; cin >> u >> v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (int u = 0; u < n; ++u) {
        if (adj[u].size() < 4) continue;
        for (int start_node : adj[u]) {
            vi parent(n, -1);
            vi dist(n, -1);
            queue<int> q;

            dist[start_node] = 0;
            q.push(start_node);

            int end_node = -1;
            while (!q.empty()) {
                int curr = q.front();
                q.pop();

                for (int next_node : adj[curr]) {
                    if (next_node == u) {
                        if (curr != start_node) {
                            end_node = curr;
                            goto found_cycle;
                        }
                        continue;
                    }
                    if (dist[next_node] == -1) {
                        dist[next_node] = dist[curr] + 1;
                        parent[next_node] = curr;
                        q.push(next_node);
                    }
                }
            }
            continue;

            found_cycle:
            if (end_node != -1) {
                cout << "YES" << endl;
                vector<pii> edges;
                edges.push_back({u, start_node});
                edges.push_back({u, end_node});
                int temp = end_node;
                while (temp != start_node) {
                    edges.push_back({temp, parent[temp]});
                    temp = parent[temp];
                }
                set<int> cycle_nodes;
                cycle_nodes.insert(u);
                cycle_nodes.insert(start_node);
                int curr = end_node;
                while(curr != -1) { cycle_nodes.insert(curr); curr = parent[curr]; }
                int count = 0;
                for (int neighbor : adj[u]) {
                    if (neighbor != start_node && neighbor != end_node) {
                        edges.push_back({u, neighbor});
                        count++;
                    }
                    if (count == 2) break;
                }
                cout << edges.size() << endl;
                for (auto& edge : edges) {
                    cout << edge.first + 1 << " " << edge.second + 1 << endl;
                }
                return;
            }
        }
    }

    cout << "NO" << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}
