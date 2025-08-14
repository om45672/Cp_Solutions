#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

int dp[12][28][280];
string n;
int m, targetSum;

int f(int idx, int carry, int rem) {
    if (idx < 0) return (carry == 0 && rem == 0);
    if (rem < 0) return 0;

    int &res = dp[idx][carry][rem];
    if (res != -1) return res;
    res = 0;

    int nd = n[idx] - '0';
    for (int a = 0; a <= 9; ++a) {
        for (int b = 0; b <= 9; ++b) {
            for (int c = 0; c <= 9; ++c) {
                int sum = a + b + c + carry;
                if (sum % 10 == nd) {
                    res += f(idx - 1, sum / 10, rem - (a + b + c));
                }
            }
        }
    }
    return res;
}

void solve() {
    cin >> n;
    m = n.size();
    targetSum = 0;
    for (char ch : n) targetSum += (ch - '0');
    memset(dp, -1, sizeof(dp));
    cout << f(m - 1, 0, targetSum) << "\n";
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
