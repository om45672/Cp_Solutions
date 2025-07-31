#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

bool has7(int x) {
    while (x) {
        if (x % 10 == 7) return true;
        x /= 10;
    }
    return false;
}

void solve() {
    int n;
    cin >> n;
    if (has7(n)) {
        cout << 0 << "\n";
        return;
    }
    int ans = LLONG_MAX;
    for (int len = 1; len <= 10; ++len) {
        int nine = stoll(string(len, '9'));
        int x = n;
        for (int cnt = 1; cnt <= 100; ++cnt) {
            x += nine;
            if (has7(x)) {
                ans = min(ans, cnt);
                break;
            }
        }
    }
   cout<<ans<<endl;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t;
    cin >> t;
    while (t--) solve();
}
