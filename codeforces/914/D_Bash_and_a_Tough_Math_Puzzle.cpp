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
struct SegTree{
    int n;
    vi seg;
    SegTree(vi& a){
        this->n = sz(a);
        seg.assign(4*n,0);
        build(1,1,n,a);
    }
    void build(int node,int l,int r,vi& a){
        if(l==r){
            seg[node] = a[l-1];
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        seg[node] = gcd(seg[2*node],seg[2*node+1]);
    }
    void update(int node,int l,int r,int pos,int val){
        if(l==r){
            seg[node] = val;
            return ;
        }
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*node,l,mid,pos,val);
        else update(2*node+1,mid+1,r,pos,val);
        seg[node] = gcd(seg[2*node],seg[2*node+1]);
    }
    int bad;
    int query(int node,int l,int r,int ql,int qr,int x){
        if(bad>1 or l>qr or r<ql) return 0;
        if(l>=ql and r<=qr){
            int gc = seg[node];
            if(gc%x==0) return (r-l+1);
            if(l==r){
                bad++;
                return 0;
            }
        }
        int mid = (l+r)>>1;
        return query(2*node,l,mid,ql,qr,x)+query(2*node+1,mid+1,r,ql,qr,x);
    }
};
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    fr(i,n) cin>>a[i];
    SegTree st(a);
    int q; cin>>q;
    while(q--){
        int t; cin>>t;
        if(t&1){
            int l,r,x; cin>>l>>r>>x;
            st.bad =0;
            int cnt = st.query(1,1,n,l,r,x);
            // debug(cnt);
            if(cnt>=(r-l)) yes;
            else no;
        }
        else{
            int i,y; cin>>i>>y;
            st.update(1,1,n,i,y);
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