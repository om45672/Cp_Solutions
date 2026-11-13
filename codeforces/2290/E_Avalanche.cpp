#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
#define vf views::filter
const int MOD = 1e9 + 7;
const int mod = 998244353;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << '\n'; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global

struct LazySeg {
    int n;
    vector<long long> seg, lazy;

    LazySeg(int n) : n(n) {
        seg.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }

    LazySeg(vector<long long>& a) : n(a.size()) {
        seg.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
        build(1, 0, n - 1, a);
    }

    void build(int node, int l, int r, vector<long long>& a) {
        if (l == r) {
            seg[node] = a[l];
            return;
        }

        int mid = (l + r) / 2;
        build(2 * node, l, mid, a);
        build(2 * node + 1, mid + 1, r, a);

        seg[node] = seg[2 * node] + seg[2 * node + 1];
    }

    void apply(int node, int l, int r, long long val) {
        seg[node] += (r - l + 1) * val;
        lazy[node] += val;
    }

    void push(int node, int l, int r) {
        if (lazy[node] == 0 || l == r) return;

        int mid = (l + r) / 2;

        apply(2 * node, l, mid, lazy[node]);
        apply(2 * node + 1, mid + 1, r, lazy[node]);

        lazy[node] = 0;
    }

    // Range add: a[i] += val for i in [ql, qr]
    void range_add(int node, int l, int r,
                   int ql, int qr, long long val) {
        if (r < ql || l > qr) return;

        if (ql <= l && r <= qr) {
            apply(node, l, r, val);
            return;
        }

        push(node, l, r);

        int mid = (l + r) / 2;

        range_add(2 * node, l, mid, ql, qr, val);
        range_add(2 * node + 1, mid + 1, r, ql, qr, val);

        seg[node] = seg[2 * node] + seg[2 * node + 1];
    }

    // Point update: a[idx] = val
    void point_update(int node, int l, int r,
                      int idx, long long val) {
        if (l == r) {
            seg[node] = val;
            lazy[node] = 0;
            return;
        }

        push(node, l, r);

        int mid = (l + r) / 2;

        if (idx <= mid)
            point_update(2 * node, l, mid, idx, val);
        else
            point_update(2 * node + 1, mid + 1, r, idx, val);

        seg[node] = seg[2 * node] + seg[2 * node + 1];
    }

    // Range query: sum of [ql, qr]
    long long range_query(int node, int l, int r,
                          int ql, int qr) {
        if (r < ql || l > qr) return 0;

        if (ql <= l && r <= qr)
            return seg[node];

        push(node, l, r);

        int mid = (l + r) / 2;

        return range_query(2 * node, l, mid, ql, qr)
             + range_query(2 * node + 1, mid + 1, r, ql, qr);
    }

    // Point query
    long long point_query(int idx) {
        return range_query(1, 0, n - 1, idx, idx);
    }

    // Wrapper functions
    void range_add(int l, int r, long long val) {
        range_add(1, 0, n - 1, l, r, val);
    }

    void point_update(int idx, long long val) {
        point_update(1, 0, n - 1, idx, val);
    }

    long long range_query(int l, int r) {
        return range_query(1, 0, n - 1, l, r);
    }
};

// Main Function
void solve() {
    int n,k; cin>>n>>k;
    vi a(n); fr(i,n) cin>>a[i];
    LazySeg st(n);
    int moves = 0;
    for(int i=n-1;i>=0;--i){
        int curr = a[i]+st.point_query(i);
        moves = (moves+curr)%2;
        if(i)
        st.range_add(max(0LL,i-k),i-1,curr);
    }
    if(moves) print("Alice");
    else print("Bob");
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}