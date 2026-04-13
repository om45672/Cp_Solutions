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
using vll = vector<ll>;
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

/*
    GREATEST RANGE QUERY QUESTION OF ALL TIME....
*/

struct Matrix {
    int mat[2][2];

    Matrix() {
        mat[0][0] = mat[0][1] = mat[1][0] = mat[1][1] = 0;
    }

    static Matrix identity() {
        Matrix I;
        I.mat[0][0] = 1; I.mat[1][1] = 1;
        return I;
    }

    // Inline unrolled multiplication for max speed
    inline Matrix operator*(const Matrix& other) const {
        Matrix res;
        res.mat[0][0] = (mat[0][0] * other.mat[0][0] + mat[0][1] * other.mat[1][0]) % MOD;
        res.mat[0][1] = (mat[0][0] * other.mat[0][1] + mat[0][1] * other.mat[1][1]) % MOD;
        res.mat[1][0] = (mat[1][0] * other.mat[0][0] + mat[1][1] * other.mat[1][0]) % MOD;
        res.mat[1][1] = (mat[1][0] * other.mat[0][1] + mat[1][1] * other.mat[1][1]) % MOD;
        return res;
    }
};
Matrix A, B;
struct Node {
    Matrix res;
    Node(Matrix a) {
        res.mat[0][0] = a.mat[0][0];
        res.mat[0][1] = a.mat[0][1];
        res.mat[1][0] = a.mat[1][0];
        res.mat[1][1] = a.mat[1][1];
    }
    Node() {
        res = Matrix::identity();
    }
};
Node merge(const Node &L, const Node &R) {
    Node ans;
    ans.res = L.res *R.res;
    return ans;
};
struct SegTree{
    vector<Node> seg;
    vi lazy;
    int n;
    SegTree(const string &s) {
        n = sz(s);
        seg.assign(4 * n,Node());
        lazy.assign(4 * n,0);
        build(1, 0, n - 1, s);
    };
    void flip(int node){
        swap(seg[node].res.mat[0][0], seg[node].res.mat[1][1]);
        swap(seg[node].res.mat[0][1], seg[node].res.mat[1][0]);
        lazy[node] ^= 1;
    }
    void build(int node,int l,int r,const string& s){
        if(l==r){
            seg[node] = Node(s[l] == 'A' ? A : B);
            return;
        }
        int mid = (l + r) >> 1;
        build(2 * node, l, mid, s);
        build(2 * node + 1, mid + 1, r, s);
        seg[node] = merge(seg[2 * node], seg[2 * node + 1]);
    }
    void push(int node, int l, int r) {
    if (lazy[node] == 0) return; 
    
    if (l != r) {
        flip(2 * node);   
        flip(2 * node + 1); 
    }
    
    lazy[node] = 0;
}
    void update(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql)
            return;
        if(l>=ql and r<=qr){
            flip(node);
            return;
        }
        push(node, l, r);
        int mid = (l + r) >> 1;
        update(2 * node, l, mid, ql, qr);
        update(2 * node + 1, mid + 1, r, ql, qr);
        seg[node] = merge(seg[2 * node], seg[2 * node + 1]);
    }
    Node query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql)
            return Node(Matrix::identity());
        if(l>=ql and r<=qr)
            return seg[node];
        push(node, l, r);
        int mid = (l + r) >> 1;
        return merge(query(2 * node, l, mid, ql, qr), query(2 * node + 1, mid + 1, r, ql, qr));
    }
};

// Main Function
void solve() {
    int n, q;
    cin >> n >> q;
    string s;
    cin >> s;
    SegTree st(s);
    while(q--){
        int t;
        cin >> t;
        if(t&1){
            int l, r;
            cin >> l >> r;
            --l, --r;
            st.update(1, 0, n - 1, l, r);
        } else{
            int l, r, a, b;
            cin >> l >> r >> a >> b;
            --l, --r;
            Node res = st.query(1, 0, n - 1, l, r);
            int aa = (a * res.res.mat[0][0] + b * res.res.mat[1][0]) % MOD;
            int bb = (a * res.res.mat[0][1] + b * res.res.mat[1][1]) % MOD;
            cout << aa << " " << bb << endl;
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    A.mat[0][0] = 1; A.mat[0][1] = 0;
    A.mat[1][0] = 1; A.mat[1][1] = 1;

    B.mat[0][0] = 1; B.mat[0][1] = 1;
    B.mat[1][0] = 0; B.mat[1][1] = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}