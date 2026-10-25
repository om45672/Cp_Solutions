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
int n,q; 
// Main Function
void solve() {
    cin>>n>>q;
    vi a(n);
    fr(i,n) cin>>a[i],a[i]*=-1;
    vi nxt(n+1,n),prev(n+1,-1);
    vector<int> st;
    for(int i=n-1;i>=0;--i){
        while(!st.empty() and a[st.back()]<a[i]) st.pop_back();
        if(!st.empty()) nxt[i] = st.back();
        st.pb(i);
    } st.clear();
    fr(i,n){
        while(!st.empty() and a[st.back()]>a[i]) st.pop_back();
        if(!st.empty()) prev[i] = st.back();
        st.pb(i);
    }
    vi lis3(n+1,n);
    for(int i=n-1;i>=0;--i){
        if(nxt[i]<n and prev[i]>=0) lis3[prev[i]] = min(lis3[prev[i]],nxt[i]); 
    }
    for(int i=n-1;i>=0;--i) lis3[i] = min(lis3[i],lis3[i+1]);
    fr(_,q){
        int l,r; cin>>l>>r; --l,--r;
        if(lis3[l]<=r) no;
        else yes;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}