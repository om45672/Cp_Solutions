#include <bits/stdc++.h>
using namespace std;

// Aliases
using ll = long long;
using vll = vector<ll>;
const int MOD = 998244353;

// Memoization map
map<tuple<ll, ll, ll, ll>, ll> dp;

// Recursive function with memoization
ll f(const vll& a, ll idx, ll len, ll p1, ll p2) {
    if (idx == a.size()) {
        return (len >= 3 ? 1LL : 0LL);
    }

    auto key = make_tuple(idx, len, p1, p2);
    if (dp.count(key)) return dp[key];

    ll total = 0;
    ll curParity = a[idx] % 2;

    // Option 1: Take a[idx]
    if (len < 2) {
        total += f(a, idx + 1, len + 1, p2, curParity);
    } else {
        // Check if the sum of parities is even => sum is even
        if ((p1 + p2 + curParity) % 2 == 0) {
            total += f(a, idx + 1, 3, p2, curParity);
        }
    }

    // Option 2: Skip a[idx]
    total += f(a, idx + 1, len, p1, p2);

    return dp[key] = total % MOD;
}

// Solve function
void solve() {
    ll n;
    cin >> n;
    vll a(n);
    for (auto& it : a) cin >> it;
    dp.clear();
    cout << f(a, 0, 0, -1, -1) << '\n';
}

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
