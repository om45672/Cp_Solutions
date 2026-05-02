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
/*
    observations:
    <=> each col ->it's own graph
    <=> sabke liye indi. dsu
    <=> query() -> in how many of them u,v are in same comp.? (have to opt. this)
    <=> sqrt. decomp. on size of col.???
*/

struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(const pii& x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x.first + FIXED_RANDOM) ^ splitmix64(x.second + FIXED_RANDOM);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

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
};
// Main Function
void solve() {
    int n,m;
    cin >> n >> m;
    vector<vector<pii>> adj(m + 1);
    fr(i,m){
        int a, b, c;
        cin >> a >> b >> c;
        adj[c].pb({a, b});
    }
    auto key = [&](int u, int v){
        return 1LL * u * (n + 1) + v;
    };
    int q;
    cin >> q;
    vector<pii> query(q);
    unordered_map<int, vi, custom_hash> pos;
    fr(i,q){
        cin >> query[i].ff >> query[i].ss;
        if(query[i].ff>query[i].ss)
            swap(query[i].ff, query[i].ss);
        pos[key(query[i].ff, query[i].ss)].pb(i);
    }
    int b = sqrt(m) + 1;
    vi ans(q, 0);
    rep(col,1,m){
        auto &vec = adj[col];
        if(vec.empty())
            continue;
        vi nodes;
        for(auto& [u,v]: vec)
            nodes.pb(u), nodes.pb(v);
        sort(all(nodes));
        nodes.erase(unique(all(nodes)), end(nodes));
        unordered_map<int, int, custom_hash> id;
        fr(i, sz(nodes)) id[nodes[i]] = i;

        DisjointSet dsu(sz(nodes)); // coord compress.. :( 
        for(auto& [x,y]: vec)
            dsu.merge(id[x],id[y]);
        if(sz(vec)>=b){
            fr(i,q){
                auto id1 = id.find(query[i].ff);
                auto id2 = id.find(query[i].ss);
                if(id1==id.end() or id2==id.end())
                    continue;
                if(dsu.find(id1->ss)==dsu.find(id2->ss))
                    ans[i]++;
            }
        } else {
            vector<vi> comp(sz(nodes));
            for(auto& it: nodes)
                comp[dsu.find(id[it])].pb(it);
            for(auto& arr: comp){
                int k = sz(arr);
                fr(i,k) rep(j,i+1,k-1){
                    auto it = pos.find(key(arr[i], arr[j]));
                    if(it!=pos.end()){
                        for(auto& idx: it->second)
                            ans[idx]++;
                    }
                }
            }
        }
    }
    fr(i, q) cout << ans[i]<< '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}