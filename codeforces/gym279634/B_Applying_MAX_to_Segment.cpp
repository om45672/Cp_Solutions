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
    int maxi;
    Node(int _maxi = 0){
        maxi = _maxi;
    }
};
Node merge(const Node &L, const Node &R){
    return Node(max(L.maxi,R.maxi));
};
void remax(int &x,int y){
    x = max(x,y);
}
struct Lazy{
    int n; 
    vector<Node> seg; vi lazy;
    Lazy(vi& a){
        n = sz(a);
        seg.assign(4*n,Node());
        lazy.assign(4*n,0);
        build(1,0,n-1,a);
    }
    void build(int node,int l,int r,vi& a){
        if(l==r){
            seg[node] = Node(a[l]);
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    void push(int node,int l,int r){
        if(l==r or !lazy[node]) return ;
        remax(seg[2*node].maxi,lazy[node]);
        remax(seg[2*node+1].maxi,lazy[node]);
        remax(lazy[2*node],lazy[node]);
        remax(lazy[2*node+1],lazy[node]);
        lazy[node] = 0;
    }
    void update(int node,int l,int r,int ql,int qr,int val){
       if(l>qr or r<ql) return ;
       if(l>=ql and r<=qr){
        remax(seg[node].maxi,val);
        remax(lazy[node],val);
        return ; 
       }
       push(node,l,r);
       int mid = (l+r)>>1;
       update(2*node,l,mid,ql,qr,val);
       update(2*node+1,mid+1,r,ql,qr,val);
       seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    int query(int node,int l,int r,int pos){
        if(l==r) return seg[node].maxi;
        push(node,l,r);
        int mid = (l+r)>>1;
        if(pos<=mid) return query(2*node,l,mid,pos);
        return query(2*node+1,mid+1,r,pos);
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vi a(n,0);
    Lazy st(a);
    fr(i,m){
        int type; cin>>type;
        if(type&1){
            int l,r,v; cin>>l>>r>>v;
            st.update(1,0,n-1,l,r-1,v);
        }
        else{
            int i; cin>>i;
            cout<<st.query(1,0,n-1,i)<<endl;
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