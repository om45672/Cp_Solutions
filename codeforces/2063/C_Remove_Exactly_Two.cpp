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

// Main Function
void solve() {
    int n;
    cin >> n;
    vector<vi> adj(n);
    vi deg(n);
    fr(i,n-1){
        int u, v;
        cin >> u >> v;
        --u, --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        deg[u]++;
        deg[v]++;
    }

    if (n == 2)
        print(0);
    multiset<pii> st;

    for (int i = 0; i < n; i++) {
        st.insert({deg[i], i});
    }
    int ans = 0;

    for (int u = 0; u < n; u++) {

        vector<pii> rm;
        vector<pii> added;
        st.erase(st.find({deg[u], u}));
        rm.pb({deg[u], u});
        for (int v : adj[u]) {
            st.erase(st.find({deg[v], v}));
            rm.pb({deg[v], v});

            st.insert({deg[v] - 1, v});
            added.pb({deg[v] - 1, v});
        }

        if (!st.empty()) {
            int bestSecond = st.rbegin()->first;
            ans = max(ans, deg[u] + bestSecond - 1);
        }
        for (auto &p : added)
            st.erase(st.find(p));

        for (auto &p : rm)
            st.insert(p);
    }

    cout << ans << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}