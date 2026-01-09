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
int r; 
inline int mul(int x,int y){
    return x*y%r;
}
inline int add(int x,int y){
    return (x+y)%r;
}
using T = tuple<int,int,int,int>;
T merge(T x,T y){
    auto [a,b,c,d] = x;
    auto [e,f,g,h] = y;
    int aa = add(mul(a,e),mul(b,g));
    int bb = add(mul(a,f),mul(b,h));
    int cc = add(mul(c,e),mul(d,g));
    int dd = add(mul(c,f),mul(d,h));
    return make_tuple(aa,bb,cc,dd);
}
struct SegTree{
    vector<T> seg;
    SegTree(vector<T>& a){
        int n = sz(a);
        seg.assign(4*n,{1,0,0,1});
        build(1,0,n-1,a);
    }
    void build(int node,int l,int r,vector<T>& a){
        if(l==r){
            seg[node] = a[l];
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    void update(int node,int l,int r,int pos,T val){
        if(l==r){
            seg[node] = val;
            return ;
        }
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*node,l,mid,pos,val);
        else update(2*node+1,mid+1,r,pos,val);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    T query(int node,int l,int r,int ql,int qr){
        if(qr<l or ql>r) return {1,0,0,1};
        if(l>=ql and r<=qr) return seg[node];
        int mid = (l+r)>>1;
        return merge(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
    }   
};
// Main Function
void solve() {
    cin>>r;
    int n,m; cin>>n>>m;
    vector<T> arr(n);
    for(auto& [a,b,c,d]: arr) cin>>a>>b>>c>>d;
    SegTree st(arr);
    fr(i,n){
        T t= arr[i];
        st.update(1,0,n-1,i,t);
    }
    fr(i,m){
        int l,r; cin>>l>>r;
        --l,--r;
        auto [aa,bb,cc,dd] = st.query(1,0,n-1,l,r);
        cout<<aa<<" "<<bb<<endl;
        cout<<cc<<" "<<dd<<endl;
        cout<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}