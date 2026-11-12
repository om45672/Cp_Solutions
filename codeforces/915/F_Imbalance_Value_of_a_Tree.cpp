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
#define vf views::filter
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
class DisjointSet {
    vector<int> rank, parent, size;
public:
    DisjointSet(int n) {
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        size.resize(n + 1);
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }

    int find(int node) {
        if (node == parent[node])
            return node;
        return parent[node] = find(parent[node]);
    }

    void unionByRank(int u, int v) {
        int ulp_u = find(u);
        int ulp_v = find(v);
        if (ulp_u == ulp_v) return;
        if (rank[ulp_u] < rank[ulp_v]) {
            parent[ulp_u] = ulp_v;
        }
        else if (rank[ulp_v] < rank[ulp_u]) {
            parent[ulp_v] = ulp_u;
        }
        else {
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }

    void merge(int u, int v) {
        int ulp_u = find(u);
        int ulp_v = find(v);
        if (ulp_u == ulp_v) return;
        if (size[ulp_u] < size[ulp_v]) {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
    int get(int x){
        return size[find(x)];
    }
};
int n;
vector<vi> adj;
vi a;
// Main Function
void solve() {
    cin>>n;
    a.resize(n); fr(i,n) cin>>a[i];
    adj.assign(n,{});
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    vi sm(n),bg(n); 
    iota(all(sm),0);
    iota(all(bg),0);
    stable_sort(all(sm),[&](int i,int j){
        return a[i]>a[j];
    });
    stable_sort(all(bg),[&](int i,int j){
        return a[i]<a[j];
    });
    int ans = 0;
    DisjointSet small_dsu(n),large_dsu(n);
    vi vis_sm(n,0),vis_lg(n,0);
    for(auto& node: sm){
        vis_sm[node] = 1;
        for(auto& nei: adj[node]){
            if(!vis_sm[nei]) continue;
            if(small_dsu.find(node)==small_dsu.find(nei)) continue;
            int contri = small_dsu.get(node)*small_dsu.get(nei);
            ans-=contri*a[node];
            small_dsu.merge(node,nei);
        }
    }
    for(auto& node: bg){
        vis_lg[node] = 1;
        for(auto& nei: adj[node]){
            if(!vis_lg[nei]) continue;
            if(large_dsu.find(node)==large_dsu.find(nei)) continue;
            int contri = large_dsu.get(node)*large_dsu.get(nei);
            ans+=contri*a[node];
            large_dsu.merge(node,nei);
        }
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}