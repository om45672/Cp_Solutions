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
    int sum;
    int pref;
    int suff;
    int best;
};
struct SegTree{
    int n; 
    vector<Node> seg;
    SegTree(vi& arr){
        n = sz(arr);
        seg.assign(4*n,{0,0,0,0});
        build(arr);
    }
    Node make_node(int val){
        int v = max(0LL,val);
        return {val,v,v,v};
    }
    Node merge(Node L,Node R){
        Node res;
        res.sum = L.sum+R.sum;
        res.pref = max(L.pref,L.sum+R.pref);
        res.suff = max(R.suff,R.sum+L.suff);
        res.best = max({L.best,R.best,L.suff+R.pref});
        return res;
    }
    void build(vi& arr,int idx,int l,int r){
        if(l==r){
            seg[idx] = make_node(arr[l]);
            return ;
        }
        int mid = (l+r)>>1;
        build(arr,2*idx+1,l,mid);
        build(arr,2*idx+2,mid+1,r);
        seg[idx] = merge(seg[2*idx+1],seg[2*idx+2]);
    }
    void build(vi& arr){
        build(arr,0,0,n-1);
    }
    void update(int idx,int l,int r,int pos,int val){
        if(l==r){
            seg[idx] = make_node(val);
            return ;
        }
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*idx+1,l,mid,pos,val);
        else update(2*idx+2,mid+1,r,pos,val);
        seg[idx] = merge(seg[2*idx+1],seg[idx*2+2]);
    }
    void update(int pos,int val){
        update(0,0,n-1,pos,val);
    }
    int query(){
        return seg[0].best;
    }
};

// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vi a(n);
    fr(i,n) cin>>a[i];
    SegTree st(a);
    cout<<st.query()<<endl;
    fr(i,m){
        int idx,val; cin>>idx>>val;
        st.update(idx,val);
        cout<<st.query()<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}