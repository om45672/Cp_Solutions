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
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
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
struct Node{
    int gc;
    int cnt;
    Node(int _gc=0,int _cnt=0){
        gc = _gc;
        cnt = _cnt;
    }
};
Node merge(const Node &L, const Node &R){
    Node res = Node();
    res.gc = gcd(L.gc,R.gc);
    if(res.gc==L.gc) res.cnt+=L.cnt;
    if(res.gc==R.gc) res.cnt+=R.cnt;
    return res;
}
struct SegTree{
    int n;
    vector<Node> seg;
    SegTree(vi& a){
        n = sz(a);
        seg.assign(4*n,Node());
        build(1,1,n,a);
    }
    void build(int node,int l,int r,vi& a){
        if(l==r){
            seg[node].gc = a[l-1];
            seg[node].cnt = 1;
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    Node query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return Node();
        if(l>=ql and r<=qr) return seg[node];
        int mid = (l+r)>>1;
        return merge(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
    }
};
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    fr(i,n) cin>>a[i];
    SegTree st(a);
    int t; cin>>t;
    while(t--){
        int l,r; cin>>l>>r;
        cout<<(r-l+1)-st.query(1,1,n,l,r).cnt<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}