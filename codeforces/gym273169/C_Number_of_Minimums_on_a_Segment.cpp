#include <bits/stdc++.h>
using namespace std;
#define int long long

class SegmentTree {
private:
    vector<pair<int,int>> seg; // {min, count}
    
    pair<int,int> merge(pair<int,int> a, pair<int,int> b) {
        if (a.first < b.first) return a;
        if (b.first < a.first) return b;
        return {a.first, a.second + b.second};
    }

public:
    SegmentTree(int n) {
        seg.assign(4*n, {LLONG_MAX, 0});
    }

    void build(vector<int>& a, int idx, int low, int high) {
        if (low == high) {
            seg[idx] = {a[low], 1};
        } else {
            int mid = (low + high) >> 1;
            build(a, idx<<1, low, mid);
            build(a, idx<<1|1, mid+1, high);
            seg[idx] = merge(seg[idx<<1], seg[idx<<1|1]);
        }
    }

    void update(int idx, int low, int high, int i, int v) {
        if (low == high) {
            seg[idx] = {v, 1};
            return;
        }
        int mid = (low + high) >> 1;
        if (i <= mid) update(idx<<1, low, mid, i, v);
        else update(idx<<1|1, mid+1, high, i, v);
        seg[idx] = merge(seg[idx<<1], seg[idx<<1|1]);
    }

    pair<int,int> query(int idx, int low, int high, int l, int r) {
        if (l > high || r < low) return {LLONG_MAX, 0};
        if (l <= low && high <= r) return seg[idx];
        int mid = (low + high) >> 1;
        return merge(query(idx<<1, low, mid, l, r),
                     query(idx<<1|1, mid+1, high, l, r));
    }
};

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m; cin >> n >> m;
    vector<int> arr(n);
    for (auto& it : arr) cin >> it;

    SegmentTree st(n);
    st.build(arr, 1, 0, n-1);

    for (int i = 0; i < m; ++i) {
        int type; cin >> type;
        if (type == 1) {
            int idx, v; cin >> idx >> v;
            st.update(1, 0, n-1, idx, v);
        } else {
            int l, r; cin >> l >> r;
            r--; // make [l, r) to [l, r-1]
            auto ans = st.query(1, 0, n-1, l, r);
            cout << ans.first << " " << ans.second << "\n";
        }
    }

    return 0;
}
