#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n;
    cin >> n;

    vector<int> fact;
    int f = 1;
    for (int i = 1; i <= 15; ++i) {
        f *= i;
        if (f > 1e12) break;
        fact.push_back(f);
    }

    int ans = __builtin_popcountll(n); // All powers of 2

    int total = fact.size();
    for (int mask = 0; mask < (1 << total); ++mask) {
        int sum = 0, cnt = 0;
        for (int i = 0; i < total; ++i) {
            if (mask & (1 << i)) {
                sum += fact[i];
                ++cnt;
            }
        }
        if (sum > n) continue;
        int remaining = n - sum;
        cnt += __builtin_popcountll(remaining); 
        ans = min(ans, cnt);
    }

    cout<<ans<<endl; 
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}