#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define int ll
#define all(x) (x).begin(), (x).end()

void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

int compute_area(vector<pair<int, int>>& p, int skip_idx) {
    int xmin = LLONG_MAX, xmax = LLONG_MIN;
    int ymin = LLONG_MAX, ymax = LLONG_MIN;
    for (int i = 0; i < p.size(); ++i) {
        if (i == skip_idx) continue;
        xmin = min(xmin, p[i].first);
        xmax = max(xmax, p[i].first);
        ymin = min(ymin, p[i].second);
        ymax = max(ymax, p[i].second);
    }
    int area = (xmax - xmin + 1) * (ymax - ymin + 1);
    if(area<p.size()) area+=(min((xmax-xmin+1),(ymax-ymin+1)));
    return area;
}

void solve() {
    int n;
    cin >> n;
    vector<pair<int, int>> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i].first >> p[i].second;
    }

    if (n == 1) {
        cout << 1 << "\n";
        return;
    }

    // Sort by x and y
    vector<int> idx(n);
    iota(all(idx), 0);

    vector<int> candidates;

    sort(all(idx), [&](int a, int b) { return p[a].first < p[b].first; });
    for (int i = 0; i < min(2LL, n); ++i) candidates.push_back(idx[i]);
    for (int i = n - 2; i < n; ++i) if (i >= 0) candidates.push_back(idx[i]);

    sort(all(idx), [&](int a, int b) { return p[a].second < p[b].second; });
    for (int i = 0; i < min(2LL, n); ++i) candidates.push_back(idx[i]);
    for (int i = n - 2; i < n; ++i) if (i >= 0) candidates.push_back(idx[i]);

    // Try removing each of these candidates
    int res = LLONG_MAX;
    for (int i : candidates) {
        res = min(res, compute_area(p, i));
    }

    cout << res << "\n";
}

signed main() {
    OmPatel();
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
