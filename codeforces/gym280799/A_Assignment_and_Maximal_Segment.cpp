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
Node merge(const Node &L, const Node &R){
    Node res;
    res.sum = L.sum+R.sum;
    res.pref = max(L.pref,L.sum+R.pref);
    res.suff = max(R.suff,R.sum+L.suff);
    res.best = max({L.best,R.best,L.suff+R.pref});
    return res;
}
Node make_node(int val){
    int v = max(0LL,val);
    return {val,v,v,v};
}
struct Lazy{
    int n; 
    vector<Node> seg;vi lazy;
    Lazy(int n){
        this->n = n;
        seg.assign(4*n,{0,0,0,0});
        lazy.assign(4*n,LINF);
    }
    void apply(int node,int l,int r,int val){
        seg[node].sum = (r-l+1)*val;
        lazy[node] = val;
        val = max(0LL,val);
        seg[node].pref = (r-l+1)*val;
        seg[node].suff = (r-l+1)*val;
        seg[node].best = (r-l+1)*val;
    }
    void push(int node,int l,int r){
        if(lazy[node]==LINF or l==r) return ;
        int mid = (l+r)>>1;
        apply(2*node,l,mid,lazy[node]);
        apply(2*node+1,mid+1,r,lazy[node]);
        lazy[node] = LINF;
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
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    int query(){
        return seg[1].best;
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    Lazy st(n);
    fr(i,m){
        int l,r,v;  cin>>l>>r>>v;
        st.update(1,0,n-1,l,r-1,v);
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