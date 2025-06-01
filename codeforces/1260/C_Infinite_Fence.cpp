#include <bits/stdc++.h>
using namespace std;
#define int long long

// Fast I/O
void fastio() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

// GCD function
int gcd(int a, int b) {
    return b ? gcd(b, a % b) : a;
}

// Solve function for each test case
void solve() {
    int r, b, k;
    cin >> r >> b >> k;

    // Ensure r <= b
    if (r > b) swap(r, b);

    int g = gcd(r, b);

    // Compute max consecutive planks of one color possible
    int max_consecutive = (b - g + r - 1) / r;

    if (max_consecutive >= k) {
        cout << "REBEL\n";
    } else {
        cout << "OBEY\n";
    }
}

// Main driver
signed main() {
    fastio();
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
