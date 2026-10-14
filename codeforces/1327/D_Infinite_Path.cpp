#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;

#define int long long
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define fr(i,n) for(int i = 0; i < (n); ++i)

void solve() {
    int n;
    cin >> n;

    vi p(n), c(n);
    fr(i, n) cin >> p[i], --p[i];
    fr(i, n) cin >> c[i];

    vi vis(n, 0);
    int ans = n + 1;

    fr(i, n) {
        if (vis[i]) continue;

        vi cyc;
        int j = i;

        while (!vis[j]) {
            vis[j] = 1;
            cyc.pb(j);
            j = p[j];
        }

        int len = sz(cyc);

        // Try every divisor of this cycle length.
        for (int d = 1; d <= len; ++d) {
            if (len % d != 0 || d >= ans) continue;

            // Check whether some residue class modulo d
            // contains only elements of the same color.
            bool found = false;

            for (int r = 0; r < d && !found; ++r) {
                bool valid = true;

                for (int pos = r + d; pos < len; pos += d) {
                    if (c[cyc[pos]] != c[cyc[r]]) {
                        valid = false;
                        break;
                    }
                }

                if (valid) found = true;
            }

            if (found) {
                ans = d;
            }
        }
    }

    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        solve();
    }

    return 0;
}