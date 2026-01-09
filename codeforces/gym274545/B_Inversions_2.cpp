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
    SegTree(int n){
        this->n = n;
        seg.assign(4*n,0);
    }
    void update(int node,int l,int r,int pos,int val){
        if(l==r){
            seg[node] = val;
            return ;
        }
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*node,l,mid,pos,val);
        else update(2*node+1,mid+1,r,pos,val);
        seg[node] = seg[2*node]+seg[2*node+1];
    }
    int Kth_one(int node,int l,int r,int k){
        if(l==r) return l;
        int left = seg[2*node];
        int mid = (l+r)>>1;
        if(left>k) return Kth_one(2*node,l,mid,k);
        return Kth_one(2*node+1,mid+1,r,k-left);
    };
};
// Main Function
void solve() {
    int n; cin>>n;
    int rem = n;
    vi a(n);
    fr(i,n) cin>>a[i];
    stack<int> st;
    SegTree seg(n);
    rep(i,1,n) seg.update(1,1,n,i,1);
    while(!a.empty()){
        int back = a.back(); a.pop_back();
        back = rem-back-1;
        int pos = seg.Kth_one(1,1,n,back);
        st.push(pos);
        seg.update(1,1,n,pos,0);
        rem--;
    }
    while(!st.empty()){
        cout<<st.top()<<" ";
        st.pop();
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}