#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 20;
int dp[N][2][2];
string L, R;
int len;

inline int f(int idx, bool down, bool up) {
    if (idx == len) return 0;
    if (dp[idx][down][up] != -1) return dp[idx][down][up];

    int res = 1e9;
    char lo = down ? L[idx] : '0';
    char hi = up ? R[idx] : '9';

    for (char d = lo; d <= hi; ++d) {
        int add = 0;
        bool ndown = (down && d == L[idx]);
        bool nup   = (up && d == R[idx]);
        if (d == L[idx]) add++;
        if (d == R[idx]) add++;
        res = min(res, add + f(idx + 1, ndown, nup));
    }

    return dp[idx][down][up] = res;
}

void solve() {
    cin >> L >> R;
    len = L.size();
    memset(dp, -1, sizeof(dp));
    cout << f(0, 1, 1) << '\n';
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int t; cin >> t;
    while (t--) solve();
}
