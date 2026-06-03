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
int f(vi& a){
    int n = sz(a);
    vi pref(n + 1, 0);
    fr(i, n) pref[i + 1] = pref[i] + a[i];
    vi l(n), r(n);
    //  pge
    {
        stack<int> st;
        fr(i,n){
            while(!st.empty() and a[st.top()]<=a[i])
                st.pop();
            l[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }
    }
    // nge
    {
        stack<int> st;
        per(i,n-1,0){
            while(!st.empty() and a[st.top()]<a[i])
                st.pop();
            r[i] = st.empty() ? n : st.top();
            st.push(i);
        }
    }
    int m = n + 1;
    vi segmin(4 * m), segmax(4 * m);
    auto build = [&](this auto&& build,int node,int l,int r){
        if(l==r){
            segmin[node] = segmax[node] = pref[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(node << 1, l, mid);
        build(node << 1 | 1, mid + 1, r);
        segmin[node] = min(segmin[node << 1],
                           segmin[node << 1 | 1]);

        segmax[node] = max(segmax[node << 1],
                           segmax[node << 1 | 1]);
    };
    auto querymin = [&](this auto&& querymin,int node,int l,int r,int ql,int qr)->int{
        if(ql<=l and r<=qr)
            return segmin[node];
        int mid = (l + r) >> 1;
        int res = LINF;
        if(ql<=mid)
            res = min(res, querymin(node << 1, l, mid, ql, qr));
        if(qr>mid)
            res = min(res, querymin(node << 1 | 1, mid + 1, r, ql, qr));
        return res;
    };
    auto querymax = [&](this auto&& querymax,int node,int l,int r,int ql,int qr)->int{
        if(ql<=l and r<=qr)
            return segmax[node];
        int mid = (l + r) >> 1;
        int res = -LINF;
        if(ql<=mid)
            res = max(res, querymax(node << 1, l, mid, ql, qr));
        if(qr>mid)
            res = max(res, querymax(node << 1 | 1, mid + 1, r, ql, qr));
        return res;
    };
    build(1, 0, n);
    int ans = 0;
    fr(i,n){
        int mn = querymin(1, 0, n, l[i] + 1, i);
        int mx = querymax(1, 0, n, i + 1, r[i]);
        int best = mx - mn;
        ans = max(ans, best - a[i]);
    }
    return ans;
}
// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    fr(i, n) cin >> a[i];
    int maxi = *max_element(all(a));
    if(maxi<=0)
        print(0);
    print(f(a));
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}