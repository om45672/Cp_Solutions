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
    int f,s;
    int fs,sf;
    Node(){
        f = s =fs = sf = 0;
    }
    void flip(){
        swap(f,s);
        swap(fs,sf);
    }
};
Node make_node(char ch){
    Node res;
    if(ch=='4') res.f = res.fs = res.sf = 1;  
    else res.s = res.sf = res.fs = 1;
    return res;
}
Node merge(const Node &L, const Node &R){
    Node res;
    res.f = L.f+R.f;
    res.s = L.s+R.s;
    res.fs = max(L.f+R.fs,L.fs+R.s);
    res.sf = max(L.s+R.sf,L.sf+R.f);
    return res;
};
struct SegTree{
    int n;
    vector<Node> seg;
    vi lazy;
    SegTree(string& s){
        n = sz(s);
        seg.assign(4*n,Node());
        lazy.assign(4*n,0);
        build(1,1,n,s);
    }
    void build(int node,int l,int r,string& s){
        if(l==r){
            seg[node] = make_node(s[l-1]);
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,s);
        build(2*node+1,mid+1,r,s);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    void push(int node,int l,int r){
        if(!lazy[node] or l==r) return ;
        lazy[2*node]^=lazy[node];
        lazy[2*node+1]^=lazy[node];
        seg[2*node].flip();
        seg[2*node+1].flip();
        lazy[node] = 0;
    }
    void change(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return ;
        if(l>=ql and r<=qr){
            seg[node].flip();
            lazy[node]^= 1;
            return ;
        }
        push(node,l,r);
        int mid = (l+r)>>1;
        change(2*node,l,mid,ql,qr);
        change(2*node+1,mid+1,r,ql,qr);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    Node query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return Node();
        if(l>=ql and r<=qr) return seg[node];
        push(node,l,r);
        int mid = (l+r)>>1;
        return merge(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    string s; cin>>s;
    SegTree st(s);
    fr(i,m){
        string type; cin>>type;
        if(type[0]=='c') cout<<st.query(1,1,n,1,n).fs<<endl;
        else{
            int l,r; cin>>l>>r;
            st.change(1,1,n,l,r);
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