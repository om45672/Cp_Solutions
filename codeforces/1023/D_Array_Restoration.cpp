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
struct SegTree {
    int n; 
    vi seg;
    SegTree(vi& a){
        n = sz(a);
        seg.assign(4*n, INF);
        build(1,0,n-1,a);
    }
    void pull(int node){
        seg[node] = min(seg[2*node], seg[2*node+1]); 
    }
    void build(int node,int l,int r,vi& a){
        if(l==r){
            seg[node] = a[l];
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        pull(node);
    }
    int query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return INF;
        if(l>=ql and r<=qr) return seg[node];
        int mid = (l+r)>>1;
        return min(query(2*node,l,mid,ql,qr), query(2*node+1,mid+1,r,ql,qr));
    }
};

void solve() {
    int n,q; cin>>n>>q;
    vi a(n);
    int zeros = 0;
    bool has_q = false;
    fr(i,n){
        cin>>a[i];
        zeros+=a[i]==0;
        if(a[i]==q) has_q=1;
    }
  
    if(zeros==n){
        yes;
        fr(i,n) cout<<q<<" \n"[i==n-1];
        return;
    }
    if(!has_q){
        int idx = -1;
        fr(i,n) if(a[i]==0){
            idx = i;
            break;
        }
        if(idx!=-1) a[idx]=q;
        else print("NO");
    }

    rep(i,1,n-1)  if(a[i]==0 and a[i-1]!=0) a[i] = a[i-1];
    per(i,n-2,0) if(a[i]==0 and a[i+1]!=0) a[i] = a[i+1];

    SegTree st(a);
   
    vector<pii> pos(q+1,{-1,-1});
    for(int i=0;i<n;++i){
        if(pos[a[i]].ff==-1) pos[a[i]].ff=i;
        pos[a[i]].ss = i;
    }

    rep(i, 1, q) {
        if(pos[i].ff == -1) continue;
        int min_val = st.query(1, 0, n-1, pos[i].ff, pos[i].ss);
        if(min_val < i) print("NO");
    }

    yes;
    fr(i,n) cout<<a[i]<<" \n"[i==n-1];
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}