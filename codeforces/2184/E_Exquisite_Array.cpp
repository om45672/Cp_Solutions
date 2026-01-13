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
inline int nc2(int x){
    return x*(x+1)/2;
}
vi NSE(vi& a){
    int n = sz(a);
    vi nse(n, n);
    stack<int> st;
    per(i, n-1, 0){
        while(!st.empty() && a[st.top()] > a[i])
            st.pop();
        if(!st.empty())
            nse[i] = st.top();
        st.push(i);
    }
    return nse;
}
vi PSE(vi& a){
    int n = sz(a);
    vi pse(n,-1);
    stack<int> st;
    fr(i,n){
        while(!st.empty() and a[st.top()]>=a[i]){
            st.pop();
        }
        if(!st.empty()){
            pse[i] = st.top();
        }
        st.push(i);
    }
    return pse;
}
// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    fr(i,n) cin>>a[i];
    vi diff(n - 1);
    for (int i = 1; i < n; i++)
        diff[i - 1] = abs(a[i] - a[i - 1]);
    // debug(diff);
    vi ans(n, 0);
    vi nse = NSE(diff);
    vi pse = PSE(diff);
    for (int i = 0; i <sz(diff); i++) {
        int left = i - pse[i];
        int right = nse[i] - i;
        ans[diff[i]]+=left*right;
    }
    for (int i=n-2;i>=1;--i)
        ans[i]+=ans[i+1];
    for (int i = 1; i < n; i++) {
        cout<<ans[i]<<" ";
    }
    cout<<endl;
}


signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}