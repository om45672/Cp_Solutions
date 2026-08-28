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
struct Line{
    int m,c; 
    int get(int x){
        return m*x+c;
    }
};
struct Node{
    Line line = {0,-LINF};
    Node *l =nullptr,*r = nullptr;
};
struct SegTree{
    int L,R;
    Node* root = nullptr;
    SegTree(int L,int R): L(L),R(R){}
    void add(Node*& node,int l,int r,Line nw){
        if(l>r) return ;
        if(!node) node = new Node();
        int mid = (l+r)>>1;
        bool middle = nw.get(mid)>node->line.get(mid);
        bool left = nw.get(l)>node->line.get(l);
        if(middle) swap(nw,node->line);
        if(l==r) return ;
        if(left!=middle) add(node->l,l,mid,nw);
        else add(node->r,mid+1,r,nw);
    }
    void add(int m,int c){
        return add(root,L,R,{m,c}),void();
    }
    int query(Node*& node,int l,int r,int pos){
        if((!node) or (l>r)) return -LINF;
        int ans = node->line.get(pos);
        if(l==r) return ans;
        int mid = (l+r)>>1;
        if(pos<=mid) ans = max(ans,query(node->l,l,mid,pos));
        else ans = max(ans,query(node->r,mid+1,r,pos));
        return ans;
    }
    int query(int val){
        return query(root,L,R,val);
    }
};
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n+1); rep(i,1,n) cin>>a[i];
    vi score(n+1,-LINF); score[0] = 0;
    vi p(n+1,0),q(n+1,0);
    rep(i,1,n){
        p[i]+=p[i-1]+a[i];
        q[i]+=q[i-1]+(i*a[i]);
    }
    int mn = 0, mx = 0;
    rep(i,1,n) {
        mn = min(mn, p[i]);
        mx = max(mx, p[i]);
    }
    SegTree st(mn, mx);
    st.add(0,0);
    rep(i,1,n){
        int m = -(i-1);
        int c = (i-1)*p[i-1]-q[i-1];
        st.add(m,c);
        score[i] = q[i]+st.query(p[i]);
    }
    cout<<ranges::max(score)<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}