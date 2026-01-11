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
const int B = 20;
// Global
struct Lazy{
    int n; 
    vector<array<int,B>> seg;
    vi lazy;
    Lazy(vi& a){
        n = sz(a);
        seg.resize(4*n);
        lazy.assign(4*n,0);
        build(1,1,n,a);
    }
    void pull(int node){
        for(int b = 0;b<B;++b)
        seg[node][b] = seg[2*node][b]+seg[2*node+1][b];
    }
    void build(int node,int l,int r,vi& a){
        if(l==r){
            for(int b=0;b<B;++b){
                seg[node][b] = (a[l-1]>>b)&1;
            }
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        pull(node);
    }
    void apply_xor(int node,int l,int r,int x){
        for(int b=0;b<B;++b){
            if((x>>b)&1){
                seg[node][b] = (r-l+1)-seg[node][b];
            }
        }
        lazy[node]^=x;
    }
    void push(int node,int l,int r){
        if(!lazy[node]) return ;
        int mid = (l+r)>>1;
        apply_xor(2*node,l,mid,lazy[node]);
        apply_xor(2*node+1,mid+1,r,lazy[node]);
        lazy[node] = 0;
    }
    void update(int node,int l,int r,int ql,int qr,int val){
        if(l>qr or r<ql) return ;
        if(l>=ql and r<=qr){
            apply_xor(node,l,r,val);
            return ;
        }
        push(node,l,r);
        int mid = (l+r)>>1;
        update(2*node,l,mid,ql,qr,val);
        update(2*node+1,mid+1,r,ql,qr,val);
        pull(node);
    }
    int query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return 0;
        if(l>=ql and r<=qr){
            int res = 0;
            for(int b=0;b<B;++b){
                res+=1LL*seg[node][b]*(1LL<<b);
            }
            return res;
        }
        push(node,l,r);
        int mid = (l+r)>>1;
        return query(2*node,l,mid,ql,qr)+query(2*node+1,mid+1,r,ql,qr);
    }
};
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n); fr(i,n) cin>>a[i];
    Lazy st(a);
    int m; cin>>m;
    fr(i,m){
        int type; cin>>type;
        if(type&1){
            int l,r; cin>>l>>r;
            cout<<st.query(1,1,n,l,r)<<endl;
        }
        else{
            int l,r,x; cin>>l>>r>>x;
            st.update(1,1,n,l,r,x);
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