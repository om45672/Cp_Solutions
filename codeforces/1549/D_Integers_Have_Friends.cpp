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
/*
    a*m+r, b*m+r, c*m+r, 
    (b-a)*m , (c-b)*m
    longest subarray with nonzero gcd+1
*/
struct SparseTable {
    vector<vector<int>> st;
    vector<int> lg;
    int n;

    SparseTable(vector<int>& a) {
        n = a.size();
        lg.resize(n + 1);

        for (int i = 2; i <= n; i++)
            lg[i] = lg[i / 2] + 1;

        st.resize(n, vector<int>(lg[n] + 1));

        for (int i = 0; i < n; i++)
            st[i][0] = a[i];

        for (int j = 1; j <= lg[n]; j++) {
            for (int i = 0; i + (1 << j) <= n; i++) {
                st[i][j] = gcd(st[i][j - 1],
                               st[i + (1 << (j - 1))][j - 1]);
            }
        }
    }

    int query(int l, int r) {
        int j = lg[r - l + 1];
        return gcd(st[l][j], st[r - (1 << j) + 1][j]);
    }
};
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n); fr(i,n) cin>>a[i];
    vi diff;
    for(int i=1;i<n;++i) diff.pb(a[i]-a[i-1]);
    int ans = 0;
    // debug(diff);
    SparseTable st(diff);
    for(int i=0;i<n-1;++i){
        int low = i,high=n-2;
        while(low<=high){
            int mid = (low+high)>>1;
            if(st.query(i,mid)>1){
                low = mid+1;
                ans = max(ans,mid-i+1);
            } else high = mid-1;
        }
    }
    print(1+ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}