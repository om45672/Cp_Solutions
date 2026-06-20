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
int n;
vi a;

// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    fr(i, n){
        cin >> a[i];
    }
    vi inc(n, 0), dec(n, 0);
    stack<int> st;
    for(int i = 0; i < n; ++i) {
        while(!st.empty() && a[st.top()] > a[i]) {
            st.pop();
        }
        if(st.empty()) {
            inc[i] = (i + 1) * a[i];
        } else {
            int lsi = st.top();
            inc[i] = inc[lsi] + (i - lsi) * a[i];
        }
        st.push(i);
    }
    while(!st.empty()) st.pop();
    for(int i = n - 1; i >= 0; --i) {
        while(!st.empty() && a[st.top()] > a[i]) {
            st.pop();
        }
        if(st.empty()) {
            dec[i] = (n - i) * a[i];
        } else {
            int rsi = st.top();
            dec[i] = dec[rsi] + (rsi - i) * a[i];
        }
        st.push(i);
    }
    int maxi = 0;
    int maxiid = -1;
    fr(i, n) {
        int curr = inc[i] + dec[i] - a[i];
        if(curr > maxi) {
            maxi = curr;
            maxiid = i;
        }
    }
    vi ans(n);
    ans[maxiid] = a[maxiid];
    
    int current_min = a[maxiid];
    for(int i = maxiid - 1; i >= 0; --i) {
        current_min = min(current_min, a[i]);
        ans[i] = current_min;
    }
    
    current_min = a[maxiid];
    for(int i = maxiid + 1; i < n; ++i) {
        current_min = min(current_min, a[i]);
        ans[i] = current_min;
    }

    for(int i = 0; i < n; ++i) {
        cout << ans[i] << " ";
    }
    cout << '\n';
} 

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}