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
struct Lazy{
    vi seg,lazy;
    int n; 
    Lazy(int n){
        this->n = n;
       seg.assign(4*n,0);
       lazy.assign(4*n,0); 
    }
    void push(int node,int l,int r){
        if(lazy[node]==0 or r-l==1) return ;
        int m = (l+r)>>1;
        seg[2*node]+=lazy[node]*(m-l);
        lazy[2*node]+=lazy[node];
        seg[2*node+1]+=lazy[node]*(r-m);
        lazy[2*node+1]+=lazy[node]; 
        lazy[node] = 0;
    }
    void update(int node,int l,int r,int ql,int qr,int val){
        if(qr<=l or r<=ql) return ;
        if(ql<=l and r<=qr){
            seg[node]+=val*(r-l);
            lazy[node]+=val;
            return ;
        }
        push(node,l,r);
        int mid = (l+r)>>1;
        update(2*node,l,mid,ql,qr,val);
        update(2*node+1,mid,r,ql,qr,val);
        seg[node] = seg[2*node]+seg[2*node+1];
    }
    int query(int node,int l,int r,int pos){
        if(r-l==1) return seg[node];
        push(node,l,r);
        int mid = (l+r)>>1;
        if(pos<mid) return query(2*node,l,mid,pos);
        return query(2*node+1,mid,r,pos);
    }
    void range_add(int l,int r,int v){
        update(1,0,n,l,r,v);
    }
    int point_query(int i){
        return query(1,0,n,i);
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    Lazy st(n);
    fr(i,m){
        int type; cin>>type;
        if(type&1){
            int l,r,v; cin>>l>>r>>v;
            st.range_add(l,r,v);
        }
        else{
            int i; cin>>i;
            cout<<st.point_query(i)<<endl;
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