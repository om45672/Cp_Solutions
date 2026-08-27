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
    int n; 
    vi seg,lazy;
    Lazy(vi& a){
        n = sz(a);
        seg.assign(4*n,0);
        lazy.assign(4*n,0);
        build(1,0,n-1,a);
    }
    void pull(int node){
        seg[node] = min(seg[2*node],seg[2*node+1]);
    }
    void build(int node,int l,int r,vi& a){
        if(l==r){
            seg[node] = a[l];
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        pull(node);
    }
    void push(int node) {
        if(!lazy[node]) return ;
        seg[2*node]+=lazy[node];
        lazy[2*node]+=lazy[node];
        seg[2*node+1]+=lazy[node];
        lazy[2*node+1]+=lazy[node];
        lazy[node] = 0;
    }
    void update(int node,int l,int r,int ql,int qr,int val){
        if(l>qr or r<ql) return ;
        if(l>=ql and r<=qr){
            seg[node]+=val;
            lazy[node]+=val;
            return ;
        }
        if(l!=r)
        push(node);
        int mid = (l+r)>>1;
        update(2*node,l,mid,ql,qr,val);
        update(2*node+1,mid+1,r,ql,qr,val);
        pull(node);
    }
    int query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return LINF;
        if(l>=ql and r<=qr) return seg[node];
        if(l!=r)
        push(node);
        int mid = (l+r)>>1;
        return min(
            query(2*node,l,mid,ql,qr),
            query(2*node+1,mid+1,r,ql,qr)
        );
    }
};
// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    fr(i,n) cin>>a[i];
    Lazy st(a);
    int m;
    cin >> m;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
    for (int i = 0; i < m; i++) {
        string line;
        getline(cin, line);
        stringstream ss(line);
        vi v;
        int x;
        while (ss >> x) v.push_back(x);
        if (sz(v) == 2) {
            int lf = v[0];
            int rg = v[1];
            if(rg>=lf){
                cout<<st.query(1,0,n-1,lf,rg)<<endl;
            }
            else{
                cout<<min(st.query(1,0,n-1,0,rg),st.query(1,0,n-1,lf,n-1));
                cout<<endl;
            }
        }
        else if (sz(v) == 3) {
            int lf = v[0];
            int rg = v[1];
            int val = v[2];
            if(rg>=lf) st.update(1,0,n-1,lf,rg,val);
            else{
                st.update(1,0,n-1,0,rg,val);
                st.update(1,0,n-1,lf,n-1,val);
            }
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