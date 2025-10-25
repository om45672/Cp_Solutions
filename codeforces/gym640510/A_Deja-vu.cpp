#include <bits/stdc++.h>
using namespace std;
#define int long long

int n, k;
const int MXrow = 3;
const int NEG_INF = LLONG_MIN / 4;

static int dp[1001][1 << 3][1501];
vector<vector<int>> grid;

int f(int col, int mask, int pairs);

void dfs(int row, int col, int mask, int nmask, int pairs, int &ans, int curr_sum) {
    if (row == MXrow) {
        ans = max(ans, curr_sum + f(col + 1, nmask, pairs));
        return;
    }

    if ((mask >> row) & 1) {
        dfs(row + 1, col, mask, nmask, pairs, ans, curr_sum);
        return;
    }
    dfs(row + 1, col, mask, nmask, pairs, ans, curr_sum);
    if (row + 1 < MXrow && !((mask >> (row + 1)) & 1) && pairs > 0) {
        int val = (int)grid[row][col] + grid[row + 1][col];
        dfs(row + 2, col, mask, nmask, pairs - 1, ans, curr_sum + val);
    }
    if (col + 1 < n && pairs > 0) {
        int val = (int)grid[row][col] + grid[row][col + 1];
        dfs(row + 1, col, mask, nmask | (1 << row), pairs - 1, ans, curr_sum + val);
    }
}

int f(int col, int mask, int pairs) {
    if (col == n) return (pairs == 0 ? 0 : NEG_INF); 
    int &ans = dp[col][mask][pairs];
    if (ans != NEG_INF) return ans;
    ans = NEG_INF;
    int local = NEG_INF;
    dfs(0, col, mask, 0, pairs, local, 0);
    ans = local;
    return ans;
}

void solve() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    grid.assign(MXrow, vector<int>(n));
    for (int col = 0; col < n; ++col) {
        for (int row = 0; row < MXrow; ++row) {
            cin >> grid[row][col];
        }
    }
    for (int col = 0; col <= n; ++col)
        for (int mask = 0; mask < (1 << MXrow); ++mask)
            for (int p = 0; p <= k; ++p)
                dp[col][mask][p] = NEG_INF;

    int ans = f(0, 0, k);
    cout<<ans<<endl;
}

signed main() {
    solve();
    return 0;
}
