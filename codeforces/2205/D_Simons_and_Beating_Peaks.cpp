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

// Main Function
void solve() {
    int n; cin>>n;
    vi a(n+1);
    rep(i,1,n) cin>>a[i];
    vi PGE(n+1,0);
    stack<int> st;
    rep(i,1,n){
        while(!st.empty() and a[st.top()]<a[i]) st.pop();
        if(!st.empty()) PGE[i] = st.top();
        st.push(i);
    }
    vi NGE(n+1,n+1);
    while(sz(st)) st.pop();
    per(i,n,1){
        while(!st.empty() and a[st.top()]<a[i]) st.pop();
        if(!st.empty()) NGE[i] = st.top();
        st.push(i);
    }
    vi backdp(n+2,0),frontdp(n+2,0);
    rep(i,1,n) backdp[i] = backdp[PGE[i]]+1;
    per(i,n,1) frontdp[i] = frontdp[NGE[i]]+1;
    int maxi = 0;
    rep(i,1,n) maxi = max(maxi,frontdp[i]+backdp[i]-1);
    print(n-maxi);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}