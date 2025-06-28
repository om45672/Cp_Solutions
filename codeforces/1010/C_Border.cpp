#include <bits/stdc++.h>
using namespace std;

#define int long long
#define vi vector<int>

int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

void solve() {
    int n, k;
    cin >> n >> k;
    vi a(n);
    int g = k;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        g = gcd(g, a[i]);
    }

    vi res;
    for (int d = 0; d < k; d += g) {
        res.push_back(d);
    }

    cout << res.size() << '\n';
    for (int x : res) cout << x << ' ';
    cout << '\n';
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
