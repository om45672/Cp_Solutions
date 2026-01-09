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
    vi tree;
    SegTree(vi& a){
        n = sz(a);
        tree.resize(4*n);
        build(1,0,n-1,a);
    }
    void build(int node,int l,int r,vi& a){
        if(l==r){
            tree[node]=a[l];
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        tree[node] = tree[2*node]+tree[2*node+1];
    }
    void update(int node,int l,int r,int idx){
        if(l==r){
            tree[node]^=1;
            return ;
        }
        int mid = (l+r)>>1;
        if(idx<=mid)
        update(2*node,l,mid,idx);
        else
        update(2*node+1,mid+1,r,idx);
        tree[node] = tree[2*node]+tree[2*node+1];
    }
    int Kth_one(int node,int l,int r,int k){
        if(l==r) return l;
        int left = tree[2*node];
        int mid = (l+r)>>1;
        if(k<left)
            return Kth_one(2*node,l,mid,k);
        else   
            return Kth_one(2*node+1,mid+1,r,k-left);
    }
};

// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vi a(n);
    fr(i,n) cin>>a[i];
    SegTree st(a);
    while(m--){
        int type; cin>>type;
        if(type&1){
            int i; cin>>i;
            st.update(1,0,n-1,i);
        }
        else{
            int k; cin>>k;
            cout<<st.Kth_one(1,0,n-1,k)<<endl;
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