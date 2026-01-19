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
const int N = 2e5+5;
int n,m;
int a[N],b[N];
int lazy[4*N];
void apply(int node,int l,int r,int val){
    lazy[node] = val;
}
void push(int node,int l,int r){
    if(!lazy[node] or l==r) return ;
    int mid = (l+r)>>1;
    apply(2*node,l,mid,lazy[node]);
    apply(2*node+1,mid+1,r,lazy[node]+(mid+1-l));
    lazy[node] = 0;
}
void update(int node,int l,int r,int ql,int qr,int src,int tar){
    if(l>qr or r<ql) return ;
    if(l>=ql and r<=qr){
        int base = src+(l-tar);
        apply(node,l,r,base);
        return ;
    }
    push(node,l,r);
    int mid = (l+r)>>1;
    update(2*node,l,mid,ql,qr,src,tar);
    update(2*node+1,mid+1,r,ql,qr,src,tar);
}
int query(int node,int l,int r,int pos){
    if(l==r){
        if(lazy[node]==0) return b[l];
        return a[lazy[node]];
    }
    push(node,l,r);
    int mid = (l+r)>>1;
    if(pos<=mid) return query(2*node,l,mid,pos);
    return query(2*node+1,mid+1,r,pos);
}
// Main Function
void solve() {
    cin>>n>>m;
    rep(i,1,n) cin>>a[i];
    rep(i,1,n) cin>>b[i];
    fr(i,4*N) lazy[i] = 0;
    while(m--){
        int t; cin>>t;
        if(t&1){
            int x,y,k; cin>>x>>y>>k;
            update(1,1,n,y,y+k-1,x,y);
        }
        else{
            int pos; cin>>pos;
            cout<<query(1,1,n,pos)<<endl;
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