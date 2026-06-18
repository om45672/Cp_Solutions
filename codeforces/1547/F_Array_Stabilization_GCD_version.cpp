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
struct SparseTableGCD {
    vector<vector<int>> st;
    vector<int> lg;

    SparseTableGCD(vector<int>& a) {
        int n = a.size();

        lg.resize(n + 1);
        for (int i = 2; i <= n; i++)
            lg[i] = lg[i / 2] + 1;

        int K = lg[n] + 1;
        st.assign(n, vector<int>(K));

        for (int i = 0; i < n; i++)
            st[i][0] = a[i];

        for (int j = 1; j < K; j++) {
            for (int i = 0; i + (1 << j) <= n; i++) {
                st[i][j] = gcd(
                    st[i][j - 1],
                    st[i + (1 << (j - 1))][j - 1]
                );
            }
        }
    }

    int query(int l, int r) { 
        int k = lg[r - l + 1];
        return gcd(
            st[l][k],
            st[r - (1 << k) + 1][k]
        );
    }
};
// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    int global = 0;
    fr(i, n) cin >> a[i],global=gcd(global,a[i]);
    vi b = a;
    for(auto& it: b)
        a.pb(it);
    SparseTableGCD st(a);
    int maxi = 0;
    fr(i,n){
        int low = 0, high = n - 1;
        while(low<=high){
            int mid = (low + high) >> 1;
            int gc = st.query(i, i+mid);
            if(gc==global)
                high = mid - 1;
            else
                low = mid + 1;
        }
        maxi = max(maxi, low);
    }
    print(maxi);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}