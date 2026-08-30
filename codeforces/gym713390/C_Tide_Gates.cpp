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
struct Node{
    int sum=0;
    bool pos = 1;
    Node(){};
};
Node merge(const Node& L,const Node& R){
    Node ans;
    ans.sum+=L.sum+R.sum;
    ans.pos = L.pos;
    return ans;
}
struct SegTree{
    vector<Node> seg;
    vi lazy;
    SegTree(int n){
        seg.assign(4*n,Node());
        lazy.assign(4*n,0);
    }
    int opp(int len){
        return len&1;
    }
    void push(int node,int l,int r){
        if(!lazy[node] or l==r) return;
        int mid = (l+r)>>1;
        seg[2*node].sum+=lazy[node]*opp(mid-l+1);
        lazy[2*node]+=lazy[node];
        int x = ((mid-l+1)&1)?-lazy[node]:lazy[node];
        seg[2*node+1].sum+=x*opp(r-mid);
        lazy[2*node+1]+=x;
        lazy[node] = 0;
    }
    void range(int node,int l,int r,int ql,int qr){
       if(l>qr or r<ql) return ;
       if(l>=ql and r<=qr){
        int x =((l-ql)&1)?-1:1;
        seg[node].sum+=x*opp(r-l+1);
        lazy[node]+=x;
        return ;
       }
       push(node,l,r);
       int mid = (l+r)>>1;
       range(2*node,l,mid,ql,qr);
       range(2*node+1,mid+1,r,ql,qr);
       seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    Node point(int node,int l,int r,int idx){
        if(l==r) return seg[node];
        push(node,l,r);
        int mid = (l+r)>>1;
        if(idx<=mid) return point(2*node,l,mid,idx);
        return point(2*node+1,mid+1,r,idx);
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
    int n,q;cin>>n>>q;
    SegTree st(4*n);
    fr(_,q){
        char ch; cin>>ch;
        if(ch=='S'){
            int l,r; cin>>l>>r;
            st.range(1,1,n,l,r);
        } else if(ch=='P'){
            int p; cin>>p;
            cout<<st.point(1,1,n,p).sum<<'\n';
        } else{
            int l,r; cin>>l>>r;
            cout<<st.query(1,1,n,l,r).sum<<'\n';
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}