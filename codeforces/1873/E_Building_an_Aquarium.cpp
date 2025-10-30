#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n, x;
    cin >> n >> x;
    vector<int> a(n);
    for (auto &it : a) cin >> it;

    int mx = *max_element(a.begin(), a.end());
    int low = 0, high = mx + x / n + 2;

    auto chk = [&](int mid) -> bool {
        __int128 ans = 0;
        for (auto &it : a)
            ans += max(0LL, mid - it);
        return ans <= x;
    };

    while (low <= high) {
        int mid = (low + high) >> 1;
        if (chk(mid))
            low = mid + 1;
        else
            high = mid - 1;
    }

    cout << high << "\n";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
