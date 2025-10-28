#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long
using ll = long long;
using vi = vector<int>;
const int MOD = 1e9 + 7;
const int INF = (int)1e18;

void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

vi compress_values(const vi &a) {
    vi vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vi res = a;
    for (size_t i = 0; i < a.size(); ++i)
        res[i] = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin();
    return res;
}

void solve() {
    int n;
    cin >> n;
    vi a(n), c(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> c[i];

    a = compress_values(a);

    int M = n + 2;
    vi prev(M, 0), cur(M, INF), dp_n_minus_2;
    for (int i = 0; i < n; ++i) {
        for (int maxi = 0; maxi < M; ++maxi) {
            int best = INF;
            if (a[i] <= maxi) best = min(best, prev[a[i]]);
            best = min(best, c[i] + prev[maxi]);
            cur[maxi] = best;
        }
        if (i == n - 2) dp_n_minus_2 = cur;
        swap(prev, cur);
    }

    int ans;
    if (n == 1) {
        ans = min(0LL, c[0]);
    } else {
        int keep_cost = dp_n_minus_2[a[n-1]];
        int del_cost = c[n-1] + dp_n_minus_2[M-1];
        ans = min(keep_cost, del_cost);
    }

    cout << ans << '\n';
}

signed main() {
    OmPatel();
    int T = 1;
    cin >> T;
    while (T-- > 0) solve();
    return 0;
}
