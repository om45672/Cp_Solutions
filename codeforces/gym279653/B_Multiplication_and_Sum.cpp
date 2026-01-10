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
inline int mul(int x,int y){
    return x*y%MOD;
}
inline int add(int x,int y){
    return (x+y)%MOD;
}
// Global
struct Lazy{
    int n;
    vi seg,lazy;
    Lazy(int n){
        this->n = n;
        seg.assign(4*n,0);
        lazy.assign(4*n,1);
    }
    void push(int node){
        if(lazy[node]==1) return ;
        for(int child: {2*node,2*node+1}){
            seg[child] = mul(seg[child],lazy[node]);
            lazy[child] = mul(lazy[child],lazy[node]);
        }
        lazy[node] = 1;
    }
    void pull(int node){
        seg[node] = add(seg[2*node],seg[2*node+1]);
    }
    void build(int node,int l,int r){
        if(l==r){
            seg[node] = 1;
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid);
        build(2*node+1,mid+1,r);
        pull(node);
    }
    void update(int node,int l,int r,int ql,int qr,int val){
        if(l>qr or r<ql) return ;
        if(l>=ql and r<=qr){
            seg[node] = mul(seg[node],val);
            lazy[node] = mul(lazy[node],val);
            return ;
        }
        push(node);
        int mid = (l+r)>>1;
        update(2*node,l,mid,ql,qr,val);
        update(2*node+1,mid+1,r,ql,qr,val);
        pull(node);
    }
    int query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return 0;
        if(l>=ql and r<=qr) return seg[node];
        push(node);
        int mid = (l+r)>>1;
        return add(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    Lazy st(n);
    st.build(1,0,n-1);
    fr(i,m){
        int type;
        cin>>type;
        if(type&1){
            int l,r,v; cin>>l>>r>>v;
            st.update(1,0,n-1,l,r-1,v);
        }
        else{
            int l,r; cin>>l>>r;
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