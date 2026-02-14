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
        n = sz(a);
        seg.assign(4*n,0);
        build(1,0,n-1,a);
    }
    void build(int node,int l,int r,vi& a){
        if(l==r) return seg[node]=a[l],void();
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        seg[node] = max(seg[2*node],seg[2*node+1]);
    }
    void update(int node,int l,int r,int pos,int val){
        if(l==r) return seg[node]=val,void();
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*node,l,mid,pos,val);
        else update(2*node+1,mid+1,r,pos,val);
        seg[node] = max(seg[2*node],seg[2*node+1]);
    }
    int query(int node,int l,int r,int ql,int  qr,int x){
        if(l>qr or r<ql) return -1;
        if(seg[node]<=x) return -1;
        if(l==r) return l;
        int mid = (l+r)>>1;
        int left = seg[2*node];
        if(left>x) return query(2*node,l,mid,ql,qr,x);
        return query(2*node+1,mid+1,r,ql,qr,x);
    }
};
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n); 
    fr(i,n) cin>>a[i];
    SegTree st(a);
    vi rem(n,0);
    vector<vi> res;
    int start = 0;
    while(1){
        while(start<n and rem[start]) ++start;
        if(start>=n) break;
        vi tmp;
        int curr = start;
        while(curr!=-1 and curr<n and !rem[curr]){
            tmp.pb(a[curr]);
            rem[curr] = 1;
            st.update(1,0,n-1,curr,-LINF);
            int nxt = st.query(1,0,n-1,curr+1,n-1,a[curr]);
            if(nxt==-1) break;
            curr = nxt;
        }
        res.pb(tmp);
    }
    for(auto& ii: res){
        for(auto& i: ii) cout<<i<<" ";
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