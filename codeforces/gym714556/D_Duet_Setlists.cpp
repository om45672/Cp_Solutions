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
struct SegTree {
    int n;
    vector<long long> t;

    static long long merge(long long a, long long b) {
        return max(a, b);
    }

    SegTree(int n, long long default_val = 0) : n(n) {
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
        long long resL = 0, resR = 0;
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
    int n; cin>>n;
    vi a(n); fr(i,n) cin>>a[i];
    auto temp = a;
    int m; cin>>m;
    vi b(m); fr(i,m) cin>>b[i],temp.pb(b[i]);
    sort(all(temp));
    temp.erase(unique(all(temp)),end(temp));
    unordered_map<int,vector<int>> mpp;
    fr(i,m){
        b[i] = lower_bound(all(temp),b[i])-begin(temp)+1;
        mpp[b[i]].push_back(i+1);
    }
    vi dp(m+1,0);
    SegTree st(n+m+5);
    for(auto& it: a){
        it = lower_bound(all(temp),it)-begin(temp)+1;
        auto vec = mpp[it];
        reverse(all(vec));
        for(auto& idx: vec){
            dp[idx] = max(dp[idx],1+st.query(0,idx-1));
            st.modify(idx,dp[idx]);
        }
    }
    print(ranges::max(dp));
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}