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
    vi seg;
    SegTree(int n){
        seg.assign(4*n,0);
    }
    void update(int node,int l,int r,int pos,int val){
        if(pos<l or pos>r) return ;
        if(l==r){
            seg[node]+=val;
            return ;
        }
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*node,l,mid,pos,val);
        else update(2*node+1,mid+1,r,pos,val);
        seg[node]=(seg[2*node]+seg[2*node+1]);
    }
    int query(int node,int l,int r,int pos){
        if(r<=pos) return seg[node];
        if(l>pos) return 0;
        int mid = (l+r)>>1;
        return query(2*node,l,mid,pos)+query(2*node+1,mid+1,r,pos);
    }
};

// Main Function
void solve() {
    int n,m; cin>>n>>m;
    SegTree st(n);
    fr(i,m){
        int type; cin>>type;
        if(type&1){
            int l,r,v; cin>>l>>r>>v;
            st.update(1,0,n-1,l,v);
            if(r<n)
            st.update(1,0,n-1,r,-v);
        }
        else{
            int i; cin>>i;
            cout<<st.query(1,0,n-1,i)<<endl;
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