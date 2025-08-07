#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

// Aliases
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;

// Constants
const int MOD = 1e9 + 7;

void solve() {
    int n, x;
    cin >> n >> x;
    string s;
    cin >> s;
    x--;
    if (x == 0 || x == n - 1) {
        cout << 1 <<endl;
        return;
    }
    int rday = 1;
    for (int i = x + 1; i < n; ++i) {
        if (s[i] == '#') {
            rday += (n - i);
            break;
        }
    }
    int lday = 1;
    for (int i = x - 1; i >= 0; --i) {
        if (s[i] == '#') {
            lday += (i + 1);
            break;
        }
    }
    int boundary = min(x+1, n-x);
    int ans = min(max(lday, rday), boundary);
    cout << ans <<endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
