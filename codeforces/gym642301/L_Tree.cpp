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

// Main Function
void solve() {
    int n;
    cin >> n;
    vi fa(n + 1),child(n + 1);

    for (int i = 2; i <= n; ++i) {
        cin >> fa[i];
        ++child[fa[i]];
    }
    vi leaves[2];
    for (int i = 1; i <= n; ++i) {
        if (child[i] == 0)
            leaves[0].push_back(i);
    }

    int ans = sz(leaves[0]);
    int now = 0;

    for (int i = 1; i <= n; ++i, now ^= 1) {
        if (leaves[now].empty())
            break;
        leaves[now ^ 1].clear();
        for (auto u : leaves[now]) {
            int p = fa[u];
            if (p == 0) continue;
            --child[p];
            if (child[p] == 0)
                leaves[now ^ 1].push_back(p);
        }

        ans = min(ans, i + sz(leaves[now ^ 1]));
    }

    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}