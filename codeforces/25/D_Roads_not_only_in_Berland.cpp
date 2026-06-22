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
struct DSU{
    vi p, sz;
    DSU(int n){
        p.resize(n + 1);
        sz.assign(n + 1, 1);
        iota(all(p),0);
    }
    int find(int x){
        return p[x] == x ? x : p[x] = find(p[x]);
    }
    bool unite(int a,int b){
        a = find(a), b = find(b);
        if(a==b)
            return false;
        if(sz[a]<sz[b])
            swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }
};
// Main Function
void solve() {
    int n;
    cin >> n;
    DSU dsu(n);
    vector<pii> arr;
    fr(i,n-1){
        int u, v;
        cin >> u >> v;
        if(!dsu.unite(u,v))
            arr.pb({u, v});
    }
    vector<pii> adj;
    rep(i,2,n){
        if(dsu.find(i)!=dsu.find(1)){
            adj.pb({1, i});
            dsu.unite(1, i);
        }
    }
    cout << sz(adj) << '\n';
    for (int i = 0; i < sz(arr);++i){
        cout << arr[i].ff << " " << arr[i].ss << " " << adj[i].ff << " " << adj[i].ss << '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}