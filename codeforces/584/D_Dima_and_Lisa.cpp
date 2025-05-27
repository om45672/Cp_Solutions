#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Check if number is prime
bool is_prime(ll n) {
    if (n < 2) return false;
    for (ll i = 2; i * i <= n; ++i)
        if (n % i == 0) return false;
    return true;
}

void solve() {
    ll n;
    cin >> n;

    // Case 1: n is prime itself
    if (is_prime(n)) {
        cout << 1 << '\n' << n << '\n';
        return;
    }

    // Case 2: n - 2 is prime => 2 + (n - 2)
    if (is_prime(n - 2)) {
        cout << 2 << '\n' << 2 << ' ' << (n - 2) << '\n';
        return;
    }

    // Case 3: Try to express (n - 3) as sum of two primes
    // We only need to check up to sqrt(n)
    for (ll i = 2; i <= n; ++i) {
        if (is_prime(i) && is_prime(n - 3 - i)) {
            cout << 3 << '\n' << 3 << ' ' << i << ' ' << (n - 3 - i) << '\n';
            return;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
