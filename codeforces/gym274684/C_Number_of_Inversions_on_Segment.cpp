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
    int inv;
    int cnt[41];
    Node(){
        inv = 0;
        memset(cnt,0,sizeof cnt);
    }
};
Node merge(const Node &L, const Node &R){
    Node res;
    res.inv = L.inv+R.inv;
    int pref[41];
    pref[0] = 0;
    rep(i,1,40) pref[i] = pref[i-1]+R.cnt[i];
    rep(i,1,40){
         res.inv+=1LL*L.cnt[i]*pref[i-1];
         res.cnt[i] = L.cnt[i]+R.cnt[i];
    }
    return res;
}
struct SegTree{
    vector<Node> seg;
    SegTree(vi& a){
        int n = sz(a);
        seg.assign(4*n,Node());
        build(1,1,n,a);
    };
    void build(int node,int l,int r,vi& a){
        if(l==r){
            seg[node] = Node();
            seg[node].cnt[a[l-1]] =1;
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    void update(int node,int l,int r,int pos,int val){
        if(l==r){
            seg[node] = Node();
            seg[node].cnt[val] = 1;
            return ;
        }
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*node,l,mid,pos,val);
        else update(2*node+1,mid+1,r,pos,val);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    Node query(int node,int l,int r,int ql,int qr){
        if(r<ql or l>qr) return Node();
        if(l>=ql and r<=qr) return seg[node];
        int mid = (l+r)>>1;
        if(qr<=mid) return query(2*node,l,mid,ql,qr);
        if(ql>mid) return query(2*node+1,mid+1,r,ql,qr);
        return merge(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
    }
};
// Main Function
void solve() {
    int n,q; cin>>n>>q;
    vi a(n);
    fr(i,n){
        cin>>a[i];
    }
    SegTree st(a);
    while(q--){
        int type; cin>>type;
        if(type&1){
            int x,y; cin>>x>>y;
            cout<<st.query(1,1,n,x,y).inv<<endl;
        }
        else{
            int x,y; cin>>x>>y;
            st.update(1,1,n,x,y);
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