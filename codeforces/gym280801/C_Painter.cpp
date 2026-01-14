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
const int OFF = 500'000;
const int MAXX = 10'000'05;
struct Node{
    int len;
    int cnt;
    int l,r;
    int lazy;
} seg[4*MAXX];

void apply(int node,int l,int r,int val){
    seg[node].lazy = val;
    if(val==1){
        seg[node].len = (r-l+1);
        seg[node].cnt = 1;
        seg[node].l = seg[node].r = 1;
    }
    else{
        seg[node].len = 0;
        seg[node].cnt = 0;
        seg[node].l = seg[node].r = 0;
    }
}
void push(int node,int l,int r){
    if(seg[node].lazy==-1) return ;
    int mid = (l+r)>>1;
    apply(2*node,l,mid,seg[node].lazy);
    apply(2*node+1,mid+1,r,seg[node].lazy);
    seg[node].lazy = -1;
}
void pull(int node){
    seg[node].len  =seg[2*node].len+seg[2*node+1].len;
    seg[node].l = seg[2*node].l;
    seg[node].r = seg[2*node+1].r;
    seg[node].cnt = seg[2*node].cnt+seg[2*node+1].cnt;
    if(seg[2*node].r and seg[2*node+1].l) seg[node].cnt--;
}
void update(int node,int l,int r,int ql,int qr,int val){
    if(l>qr or r<ql) return ;
    if(l>=ql and r<=qr){
        apply(node,l,r,val);
        return ;
    }
    push(node,l,r);
    int mid = (l+r)>>1;
    update(2*node,l,mid,ql,qr,val);
    update(2*node+1,mid+1,r,ql,qr,val);
    pull(node);
}

// Main Function
void solve() {
    for(int i=0;i<4*MAXX;++i) seg[i].lazy = -1;
    int n; cin>>n;
    fr(i,n){
        char c;
        int x,l;
        cin>>c>>x>>l;
        int val = (c=='B'?1:0);
        int left = x+OFF;
        int right = left+l-1;
        if(l>0) update(1,0,MAXX,left,right,val);
        cout<<seg[1].cnt<<" "<<seg[1].len<<endl;
    }    
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}