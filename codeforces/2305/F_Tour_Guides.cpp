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
int n;
vi a;
struct SegTree {
    int n;
    vector<long long> t;

    static long long merge(long long a, long long b) {
        return min(a, b);
    }

    SegTree(int n, long long default_val = LLONG_MAX) : n(n) {
        t.assign(2 * n, default_val);
    }

    SegTree(const vector<long long>& a) {
        n = a.size();
        t.resize(2 * n);
        for (int i = 0; i < n; i++) t[n + i] = a[i];
        for (int i = n - 1; i > 0; i--)
            t[i] = merge(t[i << 1], t[i << 1 | 1]);
    }

    void modify(int pos, long long val) {
        pos += n;
        t[pos] = val;
        for (pos >>= 1; pos > 0; pos >>= 1)
            t[pos] = merge(t[pos << 1], t[pos << 1 | 1]);
    }

    long long query(int l, int r) {
        long long resL = LLONG_MAX, resR = LLONG_MAX;
        l += n; r += n;
        while (l <= r) {
            if (l & 1) resL = merge(resL, t[l++]);
            if (!(r & 1)) resR = merge(t[r--], resR);
            l >>= 1; r >>= 1;
        }
        return merge(resL, resR);
    }
};
// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    fr(i,n) cin>>a[i];
    SegTree st(a);
    /*

        dp[j] = max (dp[i] + (min(a[i+1]...a[j]) <= (j-i)) )
    */
    vi dp(n,0); // max group till i , out of all such i min of it
    priority_queue<pii> pq;
    pq.push({0,1});
    fr(i,n){
        if(a[i]<=(i+1)) dp[i] = 1;
        if(!pq.empty()){
            auto [val,idx] = pq.top();
            idx*=-1;
            int mini = st.query(idx+1,i);
            int curr = val+(mini<=(i-idx));
            dp[i] = max(dp[i],curr);
        }
        pq.push({dp[i],-i});
    }
    print(dp.back());
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}