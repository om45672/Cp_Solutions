#include <bits/stdc++.h>
using namespace std;
#define int long long
#define yes cout << "YES\n"
#define no cout << "NO\n"

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto &x : a) cin >> x;

    int total_sum = accumulate(a.begin(), a.end(), 0LL);

    int max_prefix = 0, curr = 0;
    for (int i = 0; i < n - 1; ++i) {
        curr += a[i];
        max_prefix = max(max_prefix, curr);
        if (curr < 0) curr = 0;
    }

    int max_suffix = 0;
    curr = 0;
    for (int i = 1; i < n; ++i) {
        curr += a[i];
        max_suffix = max(max_suffix, curr);
        if (curr < 0) curr = 0;
    }

    if (max_prefix >= total_sum || max_suffix >= total_sum)
        no;
    else
        yes;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
}
