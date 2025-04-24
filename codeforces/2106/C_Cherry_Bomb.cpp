#include <bits/stdc++.h>
using namespace std;

// Aliases
using ll = long long;
using vi = vector<int>;

// Macros
#define fastio() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

void solve() {
    int n, k;
    cin >> n >> k;
    vi a(n), b(n);
    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;

    int x = -1;
    for (int i = 0; i < n; ++i) {
        if (b[i] != -1) {
            int curr = a[i] + b[i];
            if (x == -1) x = curr;
            else if (x != curr) {
                cout << 0 << '\n';
                return;
            }
        }
    }

    if (x != -1) {
        for (int i = 0; i < n; ++i) {
            if (b[i] == -1) {
                int val = x - a[i];
                if (val < 0 || val > k) {
                    cout << 0 << '\n';
                    return;
                }
            }
        }
        cout << 1 << '\n';
    } else {
        int lo = *max_element(all(a));
        int hi = *min_element(all(a)) + k;
        int ways = max(0LL, (ll)hi - lo + 1);
        cout << ways << '\n';
    }
}

int main() {
    fastio();
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
