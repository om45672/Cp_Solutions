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
    int n;
    vi seg;
    SegTree(int n){
        this->n = n;
        seg.assign(4*n,LINF);
    }
    void update(int node,int l,int r,int pos,int val){
        if(l==r) return seg[node]=val,void();
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*node,l,mid,pos,val);
        else update(2*node+1,mid+1,r,pos,val);
        seg[node] = min(seg[2*node],seg[2*node+1]);
    }
    int query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return LINF;
        if(l>=ql and r<=qr) return seg[node];
        int mid = (l+r)>>1;
        return min(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
    }
};
// Main Function
void solve() {
    int n,s,l; cin>>n>>s>>l;
    vi a(n+1);
    rep(i,1,n) cin>>a[i];
    vi dp(n+1,LINF);
    SegTree seg(n);
    dp[0] = 0;
    seg.update(1,0,n,0,0);
    multiset<int> ms;
    int left = 1;
    for(int r=1;r<=n;++r){
        ms.insert(a[r]);
        while(!ms.empty() and (*ms.rbegin()-*ms.begin()>s)){
            ms.erase(ms.find(a[left++]));
        }
        if(r-l+1>=left){
            int L = left-1;
            int R = r-l;
            int best = seg.query(1,0,n,L,R);
            if(best!=LINF) dp[r]=1+best;
        }
        seg.update(1,0,n,r,dp[r]);
    }
    if(dp[n]==LINF) print(-1);
    print(dp[n]);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}