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
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
struct S { int i, j, x; };
struct Edge { int to, val; };

void solve() {
    int n, q;
    if (!(cin >> n >> q)) return;
    vector<S> st(q);
    vector<vector<Edge>> adj(n);
    
    fr(k, q) {
        cin >> st[k].i >> st[k].j >> st[k].x;
        --st[k].i; --st[k].j;
        if (st[k].i != st[k].j) {
            adj[st[k].i].pb({st[k].j, st[k].x});
            adj[st[k].j].pb({st[k].i, st[k].x});
        }
    }

    vi ans(n, 0);
    vi val(n);

    for (int bit = 0; bit < 30; ++bit) {
        fill(val.begin(), val.end(), -1);
        vi forced;

        for (auto& s : st) {
            if (!((s.x >> bit) & 1)) {
                if (val[s.i] != 0) { val[s.i] = 0; forced.pb(s.i); }
                if (val[s.j] != 0) { val[s.j] = 0; forced.pb(s.j); }
            }
        }

        for (auto& s : st) {
            if (s.i == s.j && ((s.x >> bit) & 1)) val[s.i] = 1;
        }

        for (auto& it : forced) {
            for (auto& edge : adj[it]) {
                if ((edge.val >> bit) & 1) val[edge.to] = 1;
            }
        }

        fr(i, n) {
            if (val[i] == -1) {
                val[i] = 0;
                for (auto& edge : adj[i]) {
                    if ((edge.val >> bit) & 1) val[edge.to] = 1;
                }
            }
            if (val[i] == 1) ans[i] |= (1LL << bit);
        }
    }

    fr(i, n) cout << ans[i] << (i == n - 1 ? "" : " ");
    cout << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}