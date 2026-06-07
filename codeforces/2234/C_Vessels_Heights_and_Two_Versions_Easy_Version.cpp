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

// Main Function
void solve(){
    int n;
    cin >> n;
    vi a(n + 1);
    int maxi = -1, idx = -1;
    rep(i,1,n){
        cin >> a[i];
        if(a[i]>maxi){
            maxi = a[i];
            idx = i;
        }
    }
    vi arr,h,ans(n+1);
    rep(i, idx + 1, n) arr.pb(i);
    rep(i, 1, idx) arr.pb(i);
    rep(i, 0, n - 2) h.pb(a[arr[i]]);
    vi left(n, 0), right(n, 0);
    stack<pii> st;
    int sum = 0;
    fr(i,n-1){
        int val = h[i],cnt=1;
        while(!st.empty() and st.top().ff<=val){
            cnt += st.top().ss;
            sum -= st.top().ff * st.top().ss;
            st.pop();
        }
        st.push({val, cnt});
        sum += val * cnt;
        left[i+1] += sum;
    }
    while(sz(st))
        st.pop();
    sum = 0;
    per(i,n-2,0){
        int val = h[i], cnt = 1;
        while(!st.empty() and st.top().ff<=val){
            cnt += st.top().ss;
            sum -= st.top().ff * st.top().ss;
            st.pop();
        }
        st.push({val, cnt});
        sum += val * cnt;
        right[i] = sum;
    }
    fr(i, n) ans[arr[i]] = left[i] + right[i];
    rep(i, 1, n) cout << ans[i] << " \n"[i == n];
}


signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}