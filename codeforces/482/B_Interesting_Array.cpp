#include <bits/stdc++.h>
using namespace std;

#define int long long
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
struct SegTreeAnd {
    int n;
    vector<int> seg;
    SegTreeAnd(int n) : n(n), seg(4 * n + 1) {}

    void build(int node, int l, int r, const vector<int>& a) {
        if (l == r) {
            seg[node] = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(2 * node, l, mid, a);
        build(2 * node + 1, mid + 1, r, a);
        seg[node] = seg[2 * node] & seg[2 * node + 1];
    }

    int query(int node, int l, int r, int ql, int qr) {
        if (l > qr || r < ql) return (1LL << 30) - 1; 
        if (l >= ql && r <= qr) return seg[node];
        int mid = (l + r) >> 1;
        return query(2 * node, l, mid, ql, qr) & query(2 * node + 1, mid + 1, r, ql, qr);
    }
};

void solve() {
    int n, m;
    cin>>n>>m;
    vector<int> l(m), r(m), q(m);
    vector<vector<int>> pref(30, vector<int>(n + 2, 0));

    for (int i = 0; i < m; ++i) {
        cin >> l[i] >> r[i] >> q[i];
        for (int bit = 0; bit < 30; ++bit) {
            if ((q[i] >> bit) & 1) {
                pref[bit][l[i]]++;
                pref[bit][r[i] + 1]--;
            }
        }
    }

    vector<int> a(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        for (int bit = 0; bit < 30; ++bit) {
            pref[bit][i] += pref[bit][i - 1];
            if (pref[bit][i] > 0) {
                a[i] |= (1LL << bit);
            }
        }
    }

    SegTreeAnd st(n);
    st.build(1, 1, n, a);
    for (int i = 0; i < m; ++i) {
        if (st.query(1, 1, n, l[i], r[i]) != q[i]) {
            cout << "NO" << endl;
            return;
        }
    }

    cout << "YES" << endl;
    for (int i = 1; i <= n; ++i) {
        cout<<a[i]<<" ";
    }
    cout << endl;
}

signed main() {
    OmPatel();
    solve();
    return 0;
}