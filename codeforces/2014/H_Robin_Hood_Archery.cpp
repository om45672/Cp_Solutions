#include <bits/stdc++.h>
using namespace std;
#define int long long

struct Query {
    int l, r, idx;
};
int block;
bool cmp(const Query &a, const Query &b) {
    if (a.l / block != b.l / block)
        return a.l / block < b.l / block;
    return (a.l / block & 1) ? a.r > b.r : a.r < b.r;
}
void solve() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto &x : a) cin >> x;
    vector<int> comp = a;
    sort(comp.begin(), comp.end());
    comp.erase(unique(comp.begin(), comp.end()), comp.end());

    for (int i = 0; i < n; i++) {
        a[i] = lower_bound(comp.begin(), comp.end(), a[i]) - comp.begin();
    }

    vector<Query> queries(q);
    for (int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;
        --l; --r;
        queries[i] = {l, r, i};
    }
    block = sqrt(n);
    sort(queries.begin(), queries.end(), cmp);
    vector<int> freq(comp.size(), 0);
    vector<bool> ans(q);
    int curL = 0, curR = -1;
    int oddCnt = 0;
    auto add = [&](int pos) {
        int x = a[pos];
        if (freq[x] & 1) oddCnt--;
        else oddCnt++;
        freq[x]++;
    };
    auto remove = [&](int pos) {
        int x = a[pos];
        if (freq[x] & 1) oddCnt--;
        else oddCnt++;
        freq[x]--;
    };
    for (auto &qr : queries) {
        while (curL > qr.l) add(--curL);
        while (curR < qr.r) add(++curR);
        while (curL < qr.l) remove(curL++);
        while (curR > qr.r) remove(curR--);

        ans[qr.idx] = (oddCnt == 0);
    }
    for (int i = 0; i < q; i++) {
        cout << (ans[i] ? "YES\n" : "NO\n");
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
