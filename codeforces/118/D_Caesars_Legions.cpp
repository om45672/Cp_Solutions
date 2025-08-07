#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MOD = 1e8;

int n1, n2, k1, k2;
int dp[105][105][2][15];

int countWays(int foot, int horse, int last, int cnt) {
    if (foot < 0 || horse < 0) return 0;
    if (foot == 0 && horse == 0) return 1;
    if (dp[foot][horse][last][cnt] != -1) return dp[foot][horse][last][cnt];

    int res = 0;

    if (last == 0) {
        // Last was footman
        if (horse > 0)
            res += countWays(foot, horse - 1, 1, 1); // place horseman
        if (foot > 0 && cnt < k1)
            res += countWays(foot - 1, horse, 0, cnt + 1); // place another footman
    } else {
        // Last was horseman
        if (foot > 0)
            res += countWays(foot - 1, horse, 0, 1); // place footman
        if (horse > 0 && cnt < k2)
            res += countWays(foot, horse - 1, 1, cnt + 1); // place another horseman
    }

    return dp[foot][horse][last][cnt] = res % MOD;
}

void solve() {
    cin >> n1 >> n2 >> k1 >> k2;
    memset(dp, -1, sizeof(dp));
    int ans = 0;

    if (n1 > 0) ans += countWays(n1 - 1, n2, 0, 1); // start with a footman
    if (n2 > 0) ans += countWays(n1, n2 - 1, 1, 1); // start with a horseman

    cout << ans % MOD << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
