#include<bits/stdc++.h>
using namespace std;
#define int long long

int n,m;


struct LazySegTree {
    int n;
    vector<int> seg, lazy;
    vector<bool> has_lazy;

    LazySegTree(int n_) {
        n = n_;
        seg.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
        has_lazy.assign(4 * n, false);
    }

    void apply(int idx, int val) {
        seg[idx] = val;
        lazy[idx] = val;
        has_lazy[idx] = true;
    }

    void push(int idx) {
        if (!has_lazy[idx]) return;
        apply(idx * 2, lazy[idx]);
        apply(idx * 2 + 1, lazy[idx]);
        has_lazy[idx] = false;
    }

    void update(int idx, int l, int r, int ql, int qr, int val) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            apply(idx, val);
            return;
        }
        push(idx);
        int mid = (l + r) / 2;
        update(idx * 2, l, mid, ql, qr, val);
        update(idx * 2 + 1, mid + 1, r, ql, qr, val);
    }

    int query(int idx, int l, int r, int pos) {
        if (l == r) return seg[idx];
        push(idx);
        int mid = (l + r) / 2;
        if (pos <= mid) return query(idx * 2, l, mid, pos);
        else return query(idx * 2 + 1, mid + 1, r, pos);
    }

    void set_range(int l, int r, int val) { update(1, 0, n - 1, l, r, val); }
    int get(int pos) { return query(1, 0, n - 1, pos); }
};




void solve(){
    cin>>n>>m;
    using T = tuple<int,int,int>;
    vector<T> queries;
    for(int i=0;i<m;++i){
        int l,r,x; cin>>l>>r>>x;
        queries.push_back({l-1,r-1,x-1});
    }
    LazySegTree st(n);
    while(!queries.empty()){
        auto [l,r,x] = queries.back(); queries.pop_back();
        st.set_range(l,x-1,x+1);
        st.set_range(x+1,r,x+1);
    }
    for(int i=0;i<n;++i) cout<<st.get(i)<<" "; cout<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}