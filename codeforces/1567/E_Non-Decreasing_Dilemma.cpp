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
    int cnt,pref,suff,len;
    int right,left; // extreme elements;
    Node(int _cnt=0,int _pref=0,int _suff=0,int _len=0,int _right=LINF,int _left=-LINF){
        cnt = _cnt,pref=_pref,suff=_suff,len = _len,right=_right,left=_left;
    }
};
Node merge(const Node &L,const Node &R){
    Node res;
    res.len = L.len+R.len;
    res.cnt = L.cnt+R.cnt;
    res.suff = R.suff;
    res.pref = L.pref;
    res.right = R.right;
    res.left = L.left;
    if(L.right>R.left) return res;
    res.cnt+=L.suff*R.pref;
    if(L.len==L.pref) res.pref+=R.pref;
    if(R.len==R.suff) res.suff+=L.suff;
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
            seg[node] = Node(1,1,1,1,a[l-1],a[l-1]);
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    void update(int node,int l,int r,int pos,int val){
        if(l==r){
            seg[node] = Node(1,1,1,1,val,val);
            return ;
        }
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*node,l,mid,pos,val);
        else update(2*node+1,mid+1,r,pos,val);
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
    int n,q; cin>>n>>q;
    vi a(n);
    fr(i,n) cin>>a[i];
    SegTree st(a);
    while(q--){
        int t; cin>>t;
        if(t&1){
            int x,y; cin>>x>>y;
            st.update(1,1,n,x,y);
        }
        else{
            int l,r; cin>>l>>r;
            cout<<st.query(1,1,n,l,r).cnt<<endl;
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}