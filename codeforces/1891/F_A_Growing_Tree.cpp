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
struct Q{int t, v, x, time;};
vector<Q> queries;
vi euler,tin,tout,birth;
int timer;
struct Fenwick{
    int n;
    vector<int> bit;

    Fenwick(int n){
        this->n = n;
        bit.assign(n + 1, 0);
    }

    void add(int i, int val){
        for(; i <= n; i += i & -i)
            bit[i] += val;
    }

    int get(int i){
        int s = 0;
        for(; i > 0; i -= i & -i)
            s += bit[i];
        return s;
    }
    void range_add(int l,int r,int val){
        add(l, val);
        add(r + 1, -val);
    }
    int Kth(int k){
        int pos = 0, sum = 0;
        for(int i = __lg(n); i >= 0; --i){
            int pw = (1 << i);
            if(pos + pw <= n && sum + bit[pos + pw] < k){
                pos += pw;
                sum += bit[pos];
            }
        }
        return 1 + pos;
    }
};
// Main Function
void solve() {
    int q;
    cin >> q;
    queries.clear();
    adj.assign(q + 2, {});
    vi birth(q + 2);
    int n = 1;
    birth[1] = 0;
    rep(i,1,q){
        int t, v;
        cin >> t >> v;
        if(t&1){
            adj[v].pb(++n);
            adj[n].pb(v);
            birth[n] = i;
            queries.pb({1, v, 0, i});
        } else{
            int x;
            cin >> x;
            queries.pb({2, v, x, i});
        }
    }
    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    timer = 0;
    auto dfs = [&](this auto&& dfs,int node=1,int p=0)->void{
        tin[node] = ++timer;
        for(auto& nei: adj[node]){
            if(nei==p)
                continue;
            dfs(nei, node);
        }
        tout[node] = timer;
    };
    dfs();
    vector<vi> born(q+1);
    rep(i, 1, n) born[birth[i]].pb(i);
    Fenwick ft(timer);
    vi ans(n + 1);
    int idx = sz(queries) - 1;
    per(t,q,0){
        while(idx>=0 and  queries[idx].time==t){
            auto &curr = queries[idx];
            if(curr.t==2){
                ft.range_add(tin[curr.v], tout[curr.v], curr.x);
            }
            --idx;
        }
        for(auto& it: born[t])
            ans[it] = ft.get(tin[it]);
    }
    rep(i, 1, n) cout << ans[i] << " \n"[i == n];
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}