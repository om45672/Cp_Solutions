#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;

#define int long long
using vi = vector<int>;
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0)

inline long long hilbertOrder(int x, int y, int pw = 21, int rot = 0) {
    if (pw == 0) return 0;
    int h = 1 << (pw - 1);
    int seg = (x < h ? (y < h ? 0 : 3) : (y < h ? 1 : 2));
    seg = (seg + rot) & 3;
    static const int rotateDelta[4] = {3, 0, 0, 1};
    int nrot = (rot + rotateDelta[seg]) & 3;
    int nx = x & (x ^ h);
    int ny = y & (y ^ h);
    long long sub = hilbertOrder(nx, ny, pw - 1, nrot);
    long long add = (long long)seg << (2 * pw - 2);
    return add + ((seg == 1 || seg == 2) ? sub : ((1LL << (2 * pw - 2)) - sub - 1));
}

struct Query {
    int l, r, idx;
    long long ord;
};

void solve() {
    int n, t; 
    cin >> n >> t;

    vi a(n);
    int maxi = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        maxi = max(maxi, a[i]);
    }

    vector<Query> queries(t);
    for (int i = 0; i < t; i++) {
        cin >> queries[i].l >> queries[i].r;
        --queries[i].l;
        --queries[i].r;
        queries[i].idx = i;
        queries[i].ord = hilbertOrder(queries[i].l, queries[i].r);
    }

    sort(queries.begin(), queries.end(),
         [](const Query &a, const Query &b) {
             return a.ord < b.ord;
         });

    vi freq(maxi + 1, 0);
    vi res(t);
    long long ans = 0;

    auto add = [&](int i) {
        ans -= freq[a[i]] * freq[a[i]] * a[i];
        freq[a[i]]++;
        ans += freq[a[i]] * freq[a[i]] * a[i];
    };

    auto rm = [&](int i) {
        ans -= freq[a[i]] * freq[a[i]] * a[i];
        freq[a[i]]--;
        ans += freq[a[i]] * freq[a[i]] * a[i];
    };

    int l = 0, r = -1;
    for (auto &q : queries) {
        while (l > q.l) add(--l);
        while (r < q.r) add(++r);
        while (l < q.l) rm(l++);
        while (r > q.r) rm(r--);
        res[q.idx] = ans;
    }

    for (int i = 0; i < t; i++)
        cout << res[i] << '\n';
}

signed main() {
    OmPatel();
    solve();
    return 0;
}
