#include <bits/stdc++.h>
using namespace std;
#define int long long

const int maxn = 100001;
const int maxk = 21;
const int INF = 1e17;

int dp[maxk][maxn];
vector<int> a;
vector<int> freq(maxn, 0);

int curCost = 0;
int curL = 0, curR = -1;

void add(int idx) {
    int x = a[idx];
    curCost -= freq[x] * (freq[x] - 1) / 2;
    freq[x]++;
    curCost += freq[x] * (freq[x] - 1) / 2;
}

void remove(int idx) {
    int x = a[idx];
    curCost -= freq[x] * (freq[x] - 1) / 2;
    freq[x]--;
    curCost += freq[x] * (freq[x] - 1) / 2;
}

int compute_cost(int l, int r) {
    while (curR < r) add(++curR);
    while (curR > r) remove(curR--);
    while (curL < l) remove(curL++);
    while (curL > l) add(--curL);
    return curCost;
}

void dnc(int i, int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) / 2;
    pair<int, int> best = {INF, -1};

    int start = optl;
    int end = min(mid, optr);
    for (int j = start; j <= end; ++j) {
        int cost = compute_cost(j, mid);
        int val = cost + dp[i - 1][j];
        if (val < best.first) best = {val, j};
    }

    dp[i][mid + 1] = best.first;
    int opt = best.second;
    dnc(i, l, mid - 1, optl, opt);
    dnc(i, mid + 1, r, opt, optr);
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    a.resize(n);
    for (auto &it : a) cin >> it;

    for (int j = 0; j <= n; ++j) dp[0][j] = INF;
    dp[0][0] = 0;

    for (int i = 1; i <= k; ++i) {
        curL = 0; curR = -1;
        fill(freq.begin(), freq.end(), 0);
        curCost = 0;
        dnc(i, 0, n - 1, 0, n - 1);
    }
    cout<<dp[k][n]<<endl;
    return 0;
}
