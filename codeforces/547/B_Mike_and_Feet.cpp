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
struct Lazy{
    vi seg, lazy;
    int n;
    Lazy(int n): n(n),lazy(4*n,0),seg(4*n,0){}
    void push(int node){
        if(!lazy[node])
            return;
        seg[2 * node] = max(seg[2 * node], lazy[node]);
        seg[2 * node + 1] = max(seg[2 * node + 1], lazy[node]);
        lazy[2 * node] = max(lazy[2 * node], lazy[node]);
        lazy[2 * node + 1] = max(lazy[2 * node + 1], lazy[node]);
        lazy[node] = 0;
    }
    void update(int node,int l,int r,int ql,int qr,int val){
        if(l>qr  or r<ql)
            return;
        if(l>=ql and r<=qr){
            seg[node] = max(seg[node], val);
            lazy[node] = max(lazy[node], val);
            return;
        }
        int mid = (l + r) >> 1;
        push(node);
        update(2 * node, l, mid, ql, qr, val);
        update(2 * node + 1, mid + 1, r, ql, qr, val);
    }
    int query(int node,int l,int r,int pos){
        if(l==r)
            return seg[node];
        int mid = (l+r)>>1;
        push(node);
        if(pos<=mid)
            return query(2 * node, l, mid, pos);
        return query(2 * node + 1, mid + 1, r, pos);
    }
};
vi NSE(vi& a){
    int n = sz(a);
    vi nse(n, n);
    stack<int> st;
    for (int i = n - 1; i >= 0;--i){
        while(!st.empty() and a[st.top()]>=a[i])
            st.pop();
        if(!st.empty())
            nse[i] = st.top();
        st.push(i);
    }
    return nse;
}
vi PSE(vi& a){
    int n = sz(a);
    vi pse(n, -1);
    stack<int> st;
    fr(i,n){
        while(!st.empty() and a[st.top()]>=a[i])
            st.pop();
        if(!st.empty())
            pse[i] = st.top();
        st.push(i);
    }
    return pse;
}
// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    fr(i, n) cin >> a[i];
    Lazy seg(n + 1);
    vi nse = NSE(a), pse = PSE(a);
    fr(i,n) seg.update(1, 0, n-1 , 0,nse[i]-pse[i]-2, a[i]);
    fr(i, n) cout << seg.query(1, 0, n - 1, i) << " \n"[i == n - 1];
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}