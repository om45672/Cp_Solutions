#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int ans;

    if (n % 2 == 0) {
        ans = (n/2 + 1) * (n/2 + 1);
    } else {
        int k = n / 2 + 1;
        ans = 2 * k * (k+1);
    }

    cout << ans << "\n";
    return 0;
}
