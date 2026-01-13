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
struct Lazy{
    int n;
    vi seg; vector<pii> lazy;
    Lazy(int n){
        this->n = n;
        seg.assign(4*n,0);
        lazy.assign(4*n,{-1,0}); // assign,increase
    }
    int merge(int x,int y){
        return (x+y);
    }
    void apply_set(int node,int l,int r,int val){
        seg[node] = (r-l+1)*val;
        lazy[node].ff=val;
        lazy[node].ss=0;
    }
    void apply_inc(int node,int l,int r,int val){
        seg[node]+=(r-l+1)*val;
        lazy[node].ss+=val;
    }
    void push(int node,int l,int r){
        if(l==r) return ;
        int mid = (l+r)>>1;
        if(lazy[node].ff!=-1){
            apply_set(2*node,l,mid,lazy[node].ff);
            apply_set(2*node+1,mid+1,r,lazy[node].ff);
        }
        if(lazy[node].ss!=0){
            apply_inc(2*node,l,mid,lazy[node].ss);
            apply_inc(2*node+1,mid+1,r,lazy[node].ss);
        }
        lazy[node] = {-1,0};
    }
    void set(int node,int l,int r,int ql,int qr,int val){
        if(l>qr or r<ql) return ;
        if(l>=ql and r<=qr){
            apply_set(node,l,r,val);
            return ;
        }
        push(node,l,r);
        int mid = (l+r)>>1;
        set(2*node,l,mid,ql,qr,val);
        set(2*node+1,mid+1,r,ql,qr,val);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    void inc(int node,int l,int r,int ql,int qr,int val){
        if(l>qr or r<ql) return ;
        if(l>=ql and r<=qr){
            apply_inc(node,l,r,val);
            return ;
        }
        push(node,l,r);
        int mid = (l+r)>>1;
        inc(2*node,l,mid,ql,qr,val);
        inc(2*node+1,mid+1,r,ql,qr,val);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    int query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return 0;
        if(l>=ql and r<=qr) return seg[node];
        push(node,l,r);
        int mid = (l+r)>>1;
        return merge(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    Lazy st(n);
    fr(i,m){
        int type; cin>>type;
        int l,r; cin>>l>>r;
        if(type==1){
            int v; cin>>v;
            st.set(1,0,n-1,l,r-1,v);
        }
        else if(type==2){
            int v; cin>>v;
            st.inc(1,0,n-1,l,r-1,v);
        }
        else{
            cout<<st.query(1,0,n-1,l,r-1)<<endl;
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