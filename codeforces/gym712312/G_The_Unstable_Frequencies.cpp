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
#define vf views::filter
const int MOD = 1e9 + 7;
const int mod = 998244353;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << '\n'; return; } while(0)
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
const int N = 100005;
vi power;
int getDist(int node){
    return *lower_bound(all(power),node)-node; //noob :(
}
struct Node{
    int val;
    int dist;
    int set,add;
} tree[4*N];
int a[N];
void apply_set(int node,int val){
    tree[node].val = val;
    tree[node].dist = getDist(val);
    tree[node].set = val;
    tree[node].add = 0;
}
void apply_add(int node,int val){
    if(tree[node].val!=0) tree[node].val+=val;
    tree[node].dist-=val;
    tree[node].add+=val;
}
void push(int node){
    if(tree[node].set!=0){
        apply_set(2*node,tree[node].set);
        apply_set(2*node+1,tree[node].set);
        tree[node].set = 0;
    }
    if(tree[node].add!=0){
        apply_add(2*node,tree[node].add);
        apply_add(2*node+1,tree[node].add);
        tree[node].add = 0;
    }
}
void pull(int node){
    tree[node].dist = min(tree[2*node].dist,tree[2*node+1].dist);
    if(tree[2*node].val == tree[2*node+1].val and tree[2*node].val!=0){
        tree[node].val = tree[2*node].val;
    } else tree[node].val = 0;
}
void build(int node,int l,int r){
    tree[node].add = tree[node].set = 0;
    if(l==r){
        tree[node].val = a[l];
        tree[node].dist = getDist(a[l]);
        return ;
    }
    int mid = (l+r)>>1;
    build(2*node,l,mid);
    build(2*node+1,mid+1,r);
    pull(node);
}
void update_set(int node,int l,int r,int ql,int qr,int v){
    if(l>=ql and r<=qr) return apply_set(node,v),void();
    push(node);
    int mid = (l+r)>>1;
    if(ql<=mid) update_set(2*node,l,mid,ql,qr,v);
    if(qr>mid) update_set(2*node+1,mid+1,r,ql,qr,v);
    pull(node);
}
void update_add(int node,int l,int r,int ql,int qr,int v){
    if(l>=ql and r<=qr){
        if(tree[node].dist>=v) return apply_add(node,v),void();
        if(tree[node].val!=0){
            int curr = tree[node].val+v;
            apply_set(node,curr);
            return;
        }
    }
    push(node);
    int mid = (l+r)>>1;
    if(ql<=mid) update_add(2*node,l,mid,ql,qr,v);
    if(qr>mid) update_add(2*node+1,mid+1,r,ql,qr,v);
    pull(node);
}
int query_val(int node,int l,int r,int pos){
    if(l==r) return tree[node].val;
    push(node);
    int mid = (l+r)>>1;
    if(pos<=mid) return query_val(2*node,l,mid,pos);
    return query_val(2*node+1,mid+1,r,pos);
}
int query_min_dist(int node,int l,int r,int ql,int qr){
    if(l>=ql and r<=qr) return tree[node].dist;
    push(node);
    int mid = (l+r)>>1;
    int res =LINF;
    if(ql<=mid) res = min(res,query_min_dist(2*node,l,mid,ql,qr));
    if(qr>mid) res = min(res,query_min_dist(2*node+1,mid+1,r,ql,qr));
    return res;
}
// Main Function
void solve() {
    int n,q; cin>>n>>q;
    rep(i,1,n) cin>>a[i];
    build(1,1,n);
    while(q--){
        int t; cin>>t;
        if(t==1){
            int p; cin>>p;
            cout<<query_val(1,1,n,p)<<'\n';
        } else if(t==2){
            int a,b,x; cin>>a>>b>>x;
            update_set(1,1,n,a,b,x);
        } else{
            int a,b,x; cin>>a>>b>>x;
            do{
                update_add(1,1,n,a,b,x);
            } while(query_min_dist(1,1,n,a,b)==0);
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    __int128 curr = 1;
    while (curr <= LINF) {
        power.pb((long long)curr);
        curr *= 42;
    }
    while (_ --> 0x0) solve();
    return 0;
}