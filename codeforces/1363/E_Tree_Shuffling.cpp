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
int n;
vector<vi> adj;
vi b, c;
vector<pii> a;
vi tin, tout, euler;
int timer = 0;
void dfs(int node=0,int par=-1){
    tin[node] = timer++;
    euler.pb(node);
    for(auto& it: adj[node]){
        if(it==par)
            continue;
        dfs(it, node);
    }
    tout[node] = timer - 1;
}
struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void add(int idx, long long val) {
        for (++idx; idx <= n; idx += idx & -idx)
            bit[idx] += val;
    }

    long long sum(int idx) {
        long long res = 0;
        for (++idx; idx > 0; idx -= idx & -idx)
            res += bit[idx];
        return res;
    }

    long long rangeSum(int l, int r) {
        if (l > r) return 0;
        return sum(r) - (l ? sum(l - 1) : 0);
    }
};
// Main Function
void solve() {
    cin >> n;
    adj.assign(n, {});
    a.resize(n);
    b.resize(n);
    c.resize(n);
    fr(i, n) cin >> a[i].ff >> b[i] >> c[i], a[i].ss = i;
    fr(i,n-1){
        int u,v;
        cin >> u >> v;
        --u, --v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    sort(all(a));
    tin.resize(n);
    tout.resize(n);
    dfs();
    Fenwick oz(timer + 3), zo(timer + 3), done(timer + 3);
    vi sub_oz(n, 0), sub_zo(n, 0);
    auto init = [&](this auto &&init, int node = 0, int par = -1) -> void {
        if(b[node]==1 and c[node]==0)
            sub_oz[node] = 1;
        if(b[node]==0 and c[node]==1)
            sub_zo[node] = 1;
        for(auto& it: adj[node]){
            if(it==par)
                continue;
            init(it,node);
            sub_oz[node] += sub_oz[it];
            sub_zo[node] += sub_zo[it];
        }
    };
    init();
    if(sub_oz[0]!=sub_zo[0])
        print(-1);
    int ans = 0;
    for(auto& [cost,node]: a){
        if(done.sum(tin[node])>0)
            continue;
        int zero_one = sub_oz[node]+oz.rangeSum(tin[node], tout[node]);
        int one_zero = sub_zo[node]+zo.rangeSum(tin[node], tout[node]);
        int mini = min(zero_one, one_zero);
        int k = 2 * mini;
        ans += k * cost;
        oz.add(tin[node], -mini);
        zo.add(tin[node], -mini);
        done.add(tin[node], 1);
        done.add(tout[node] + 1, -1);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}