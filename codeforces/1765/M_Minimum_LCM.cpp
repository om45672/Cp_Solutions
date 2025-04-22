#include <iostream>
using namespace std;

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        if (n % 2 == 0) {
            cout << n/2 << " " << n/2 << endl;
        } else {
            long long p = -1;
            for (long long d = 2; d * d <= n; ++d) {
                if (n % d == 0) {
                    p = d;
                    break;
                }
            }
            if (p == -1) {
                // n is prime
                cout << 1 << " " << n-1 << endl;
            } else {
                long long a = n / p;
                cout << a << " " << n - a << endl;
            }
        }
    }
}

int main() {
    solve();
    return 0;
}
