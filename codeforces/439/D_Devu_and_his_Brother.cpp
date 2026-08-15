#include <bits/stdc++.h>
using namespace std;

#define int long long

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n), b(m);

    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;

    auto cost = [&](int x) {
        int ans = 0;

        for (int v : a) {
            if (v < x)
                ans += x - v;
        }

        for (int v : b) {
            if (v > x)
                ans += v - x;
        }

        return ans;
    };

    int lo = 1, hi = 1e9;

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;

        if (cost(mid) <= cost(mid + 1))
            hi = mid;
        else
            lo = mid + 1;
    }

    cout << cost(lo) << '\n';

    return 0;
}