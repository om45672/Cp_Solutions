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
const int INF = 1e18;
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
    int mn,mx;
    int cnt;
    Node(){
        mn = INF,mx=-INF,cnt=0;
    }
};
Node merge(const Node &L,const Node &R){
    Node res;
    res.mn = min(L.mn,R.mn);
    res.mx = max(L.mx,R.mx);
    res.cnt = L.cnt+R.cnt;
    return res;
}
struct SegTree{
    vector<Node> seg;
    SegTree(int n){
        seg.assign(4*n,Node());
    }
    void update(int node,int l,int r,int pos,int val){
        if(l==r){
            seg[node].mx = seg[node].mn = val;
            seg[node].cnt = 1;
            return ;
        }
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*node,l,mid,pos,val);
        else update(2*node+1,mid+1,r,pos,val);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    int destroy(int node,int l,int r,int ql,int qr,int p){
        if(seg[node].cnt==0) return 0;
        if(r<ql or l>qr) return 0;
        if(seg[node].mn>p) return 0;
        if(l==r){
            seg[node] = Node();
            return 1;
        }
        int mid = (l+r)>>1;
        int res = destroy(2*node,l,mid,ql,qr,p)+destroy(2*node+1,mid+1,r,ql,qr,p);
        seg[node] =merge(seg[2*node],seg[2*node+1]);
        return res;
    };
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    SegTree st(n);
    fr(i,m){
        int type; cin>>type;
        if(type&1){
            int i,h; cin>>i>>h;
            st.update(1,1,n,i+1,h);
        }
        else{
            int l,r,p; cin>>l>>r>>p;
            cout<<st.destroy(1,1,n,l+1,r,p)<<endl;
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