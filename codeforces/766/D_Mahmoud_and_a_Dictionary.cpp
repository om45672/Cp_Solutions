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
int n, m, q;
// Main Function
void solve() {
    cin >> n >> m >> q;
    DisjointSet dsu(2 * n);
    map<string, int> mpp;
    fr(i,n){
        string s;
        cin >> s;
        mpp[s] = i;
    }
    fr(i,m){
        int t;
        cin >> t;
        string x, y;
        cin >> x >> y;
        int xid = mpp[x], yid = mpp[y];
        if(t==1){
            if(dsu.find(xid)==dsu.find(yid+n))
                no;
            else{
                yes;
                dsu.merge(xid, yid);
                dsu.merge(xid + n, yid + n);
            }
        } else{
            if(dsu.find(xid)==dsu.find(yid))
                no;
            else{
                yes;
                dsu.merge(xid, yid + n);
                dsu.merge(xid + n, yid);
            }
        }
    }
    fr(i,q){
        string x, y;
        cin >> x >> y;
        int xid = mpp[x], yid = mpp[y];
        if(dsu.find(xid)==dsu.find(yid))
            cout << 1 << '\n';
        else if(dsu.find(xid)==dsu.find(yid+n))
            cout << 2 << '\n';
        else
            cout << 3 << '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}