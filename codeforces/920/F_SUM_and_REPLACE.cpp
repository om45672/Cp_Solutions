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
const int N = 1e6+4;
int D[N],spf[N];
void pre(){
    for(int i=1;i<N;++i) spf[i] = i;
    for(int i=2;i*i<N;++i){
        if(spf[i]==i){
            for(int j=i*i;j<N;j+=i){
                if(spf[j]==j) spf[j] = i;
            }
        }
    }
    auto get_fac = [&](int num){
        int ans = 1;
        while(num>1){
            int x = spf[num];
            int cnt =0;
            while(num%x==0){
                num/=x;
                cnt++;
            }
            ans*=(cnt+1);
        }
        return ans;
    };
    D[1] = 1;
    for(int i=2;i<N;++i){
        D[i] = get_fac(i);
    }
}
struct Node{
    int sum,mx;
    Node(int _sum=0,int _mx = 0){
        sum = _sum;
        mx = _mx;
    }
};
struct SegTree{
    int n;
    vector<Node> seg;
    vi a;
    SegTree(vi& a): a(a){
        n = sz(a);
        seg.assign(4*n,Node());
        build(1,1,n,a);
    }
    void pull(int node){
        seg[node].sum = seg[2*node].sum+seg[2*node+1].sum;
        seg[node].mx = max(seg[2*node].mx,seg[2*node+1].mx);
    }
    void build(int node,int l,int r,vi& a){
        if(l==r){
            seg[node] = Node(a[l-1],a[l-1]);
            return ;
        }
        int mid = (l+r)>>1;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        pull(node);
    }
    void update(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return ;
        if(seg[node].mx<=2) return ;
        if(l==r){
            a[l-1] = D[a[l-1]];
            seg[node] = Node(a[l-1],a[l-1]);
            return ;
        }
        int mid = (l+r)>>1;
        update(2*node,l,mid,ql,qr);
        update(2*node+1,mid+1,r,ql,qr);
        pull(node);
    }
    int query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return 0;
        if(l>=ql and r<=qr) return seg[node].sum;
        int mid = (l+r)>>1;
        return query(2*node,l,mid,ql,qr)+query(2*node+1,mid+1,r,ql,qr);
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vi a(n);
    fr(i,n) cin>>a[i];
    SegTree st(a);
    while(m--){
        int t,l,r; cin>>t>>l>>r;
        if(t&1){
            st.update(1,1,n,l,r);
        }
        else{
            cout<<st.query(1,1,n,l,r)<<endl;
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    pre();
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}