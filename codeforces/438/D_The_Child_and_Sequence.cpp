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
    int sum,maxi;
    Node(int _sum=0,int _maxi=-LINF){
        sum = _sum,maxi = _maxi;
    }
};
Node merge(const Node &L, const Node &R){
    Node res;
    res.sum = L.sum+R.sum;
    res.maxi = max(L.maxi,R.maxi);
    return res;
}
struct Lazy{
    int n;
    vector<Node> seg;
    Lazy(vi& a){
        n = sz(a);
        seg.assign(4*n,Node());
        build(1,1,n,a);
    }
    void build(int node,int l,int r,vi& a){
        if(l==r){
            seg[node] = Node(a[l-1],a[l-1]);
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    void do_mod(int node,int l,int r,int ql,int qr,int x){
        if(l>qr or r<ql) return ;
        if(l==r){
            seg[node].sum%=x;
            seg[node].maxi = seg[node].sum;
            return ;
        }
        if(seg[node].maxi<x) return ;
        int mid = (l+r)>>1;
        do_mod(2*node,l,mid,ql,qr,x);
        do_mod(2*node+1,mid+1,r,ql,qr,x);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    void set(int node,int l,int r,int pos,int val){
        if(l==r){
            seg[node] = Node(val,val);
            return ;
        }
        int mid = (l+r)>>1;
        if(pos<=mid) set(2*node,l,mid,pos,val);
        else set(2*node+1,mid+1,r,pos,val);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    Node query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return Node(0,-LINF);
        if(l>=ql and r<=qr) return seg[node];
        int mid = (l+r)>>1;
        return merge(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vi a(n);
    fr(i,n) cin>>a[i];
    Lazy st(a);
    fr(i,m){
        int t; cin>>t;
        if(t==1){
            int l,r; cin>>l>>r;
            cout<<st.query(1,1,n,l,r).sum<<endl;
        }
        else if(t==2){
            int l,r,x; cin>>l>>r>>x;
            st.do_mod(1,1,n,l,r,x);
        }
        else{
            int k,x; cin>>k>>x;
            st.set(1,1,n,k,x);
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