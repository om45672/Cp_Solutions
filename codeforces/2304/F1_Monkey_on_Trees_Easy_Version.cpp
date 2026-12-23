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
struct SegTree{
    vi seg;
    SegTree(int n): seg(4*n,INF){}
    void upd(int node,int l,int r,int pos,int val){
        if(l==r) return seg[node] = min(seg[node],val),void();
        int mid = (l+r)>>1;
        if(pos<=mid) upd(2*node,l,mid,pos,val);
        else upd(2*node+1,mid+1,r,pos,val);
        seg[node] = min(seg[2*node],seg[2*node+1]);
    }
    int query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return INF;
        if(l>=ql and r<=qr) return seg[node];
        int mid = (l+r)>>1;
        return min(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
    }
};
// phir se dp?
/*
    xj-xi+hj <= hi
    xj+hj <= hi+xi
    all the values of i<j where hi+xi is not lesser than xj+hj

    dp[j] = min of all dp[i] (i<j) such that xi+hi >= xj+hj
*/
// Main Function
void solve() {
    int n; cin>>n;
    vi x(n),h(n);
    fr(i,n) cin>>x[i]>>h[i];
    vi temp;
    fr(i,n){
        temp.pb(x[i]+h[i]);
        temp.pb(x[i]+h[i]+1);
    }
    sort(all(temp));
    temp.erase(unique(all(temp)),end(temp));
    auto get = [&](int x){
        return lower_bound(all(temp),x)-begin(temp);
    };
    int m = ssize(temp);
    SegTree st(m);
    st.upd(1,0,m-1,get(x[0]+h[0]),0);
    st.upd(1,0,m-1,get(x[0]+h[0]+1),1);
    vi dp(n,INF);
    dp[0] = 0;
    for(int j = 1; j < n; ++j){
        int id0 = get(x[j]+h[j]);
        int id1 = get(x[j]+h[j]+1);
        dp[j] = st.query(1,0,m-1,id0,m-1);
        if(dp[j] < INF){
            st.upd(1,0,m-1,id0,dp[j]);
            st.upd(1,0,m-1,id1,dp[j]+1);
        }
    }
    if(dp.back()==INF) dp.back() = -1;
    print(dp.back());
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}