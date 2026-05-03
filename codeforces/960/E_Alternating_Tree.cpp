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
namespace reroot {
    const auto exclusive = [](const auto& a, const auto& base, const auto& merge_into, int vertex) {
        int n = (int)a.size();
        using Aggregate = std::decay_t<decltype(base)>;
        std::vector<Aggregate> b(n, base);
        for (int bit = (int)std::__lg(n); bit >= 0; --bit) {
            for (int i = n - 1; i >= 0; --i) b[i] = b[i >> 1];
            int sz = n - (n & !bit);
            for (int i = 0; i < sz; ++i) {
                int index = (i >> bit) ^ 1;
                b[index] = merge_into(b[index], a[i], vertex, i);
            }
        }
        return b;
    };

    const auto rerooter = [](const auto& g, const auto& base, const auto& merge_into, const auto& finalize_merge) {
        int n = (int)g.size();
        using Aggregate = std::decay_t<decltype(base(0))>;
        using Value = std::decay_t<decltype(finalize_merge(base(0), 0, 0))>;
        std::vector<Value> root_dp(n), dp(n);
        std::vector<std::vector<Value>> edge_dp(n), redge_dp(n);

        std::vector<int> bfs, parent(n);
        bfs.reserve(n);
        bfs.push_back(0);
        for (int i = 0; i < n; ++i) {
            int u = bfs[i];
            for (auto v : g[u]) {
                if (parent[u] == v) continue;
                parent[v] = u;
                bfs.push_back(v);
            }
        }

        for (int i = n - 1; i >= 0; --i) {
            int u = bfs[i];
            int p_edge_index = -1;
            Aggregate aggregate = base(u);
            for (int edge_index = 0; edge_index < (int)g[u].size(); ++edge_index) {
                int v = g[u][edge_index];
                if (parent[u] == v) {
                    p_edge_index = edge_index;
                    continue;
                }
                aggregate = merge_into(aggregate, dp[v], u, edge_index);
            }
            dp[u] = finalize_merge(aggregate, u, p_edge_index);
        }

        for (auto u : bfs) {
            dp[parent[u]] = dp[u];
            edge_dp[u].reserve(g[u].size());
            for (auto v : g[u]) edge_dp[u].push_back(dp[v]);
            auto dp_exclusive = exclusive(edge_dp[u], base(u), merge_into, u);
            redge_dp[u].reserve(g[u].size());
            for (int i = 0; i < (int)dp_exclusive.size(); ++i)
                redge_dp[u].push_back(finalize_merge(dp_exclusive[i], u, i));
            root_dp[u] = finalize_merge(n > 1 ? merge_into(dp_exclusive[0], edge_dp[u][0], u, 0) : base(u), u, -1);
            for (int i = 0; i < (int)g[u].size(); ++i) {
                dp[g[u][i]] = redge_dp[u][i];
            }
        }

        return std::make_tuple(std::move(root_dp), std::move(edge_dp), std::move(redge_dp));
    };
} // namespace reroot

using namespace reroot;

// Example usage:
// using Aggregate = int;
// using Value = int;
// auto base = [&](int vertex) -> Aggregate {
//     return 0LL;
// };
// auto merge = [&](Aggregate vertex_dp, Value nei_dp, int vertex, int edge) -> Aggregate {
//     return vertex_dp + max(nei_dp, 0LL);
// };
// auto finalize = [&](Aggregate vertex_dp, int vertex, int edge) -> Value {
//     return vertex_dp + 2 * a[vertex] - 1;
// };
// auto [res, edge, redge] = rerooter(adj, base, merge, finalize);
// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    fr(i, n) cin >> a[i];
    vector<vi> adj(n);
    fr(i,n-1){
        int u,v;
        cin >> u >> v;
        --u, --v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    using Aggregate = array<int,4>;
    using Value = array<int,4>;
    auto base = [&](int vertex) -> Aggregate {
        return {0,1,0,0};
    };
    auto merge = [&](Aggregate vertex_dp, Value nei_dp, int vertex, int edge) -> Aggregate {
        auto [nodeOdd, nodeEven, nodeOdds, nodeEvens] = vertex_dp;
        auto [neiOdd,  neiEven,  neiOdds,  neiEvens]  = nei_dp;
        nodeOdd += neiEven;
        nodeEven += neiOdd;
        nodeOdds -= neiEvens;
        nodeEvens -= neiOdds;
        return {nodeOdd % MOD, nodeEven % MOD, nodeOdds % MOD, nodeEvens % MOD};
    };
    auto finalize = [&](Aggregate vertex_dp, int vertex, int edge) -> Value {
        auto [nodeOdd, nodeEven, nodeOdds, nodeEvens] = vertex_dp;
        return {nodeOdd, nodeEven, (nodeOdds + (long long)nodeOdd * a[vertex]) % MOD, (nodeEvens + (long long)nodeEven * a[vertex]) % MOD};
    };
    auto [res, edge, redge] = rerooter(adj, base, merge, finalize);
    int sum = 0;
    for(auto& [a,b,c,d]: res)
        sum = (sum + d + MOD) % MOD;
    print(sum);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}