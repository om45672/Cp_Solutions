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
    dp[taken][i] = max(dp[taken-1][j]) for all j >= i-k
*/
struct SegTree{
    vector<vi> st;
    int LOG;

    SegTree(){}
    void init(vi& a){
        int n = sz(a);
        LOG = 64 - __builtin_clzll(n);
        st.assign(LOG, vi(n, -LINF));
        st[0] = a;
        for(int j = 1; j < LOG; ++j){
            for(int i = 0; i + (1LL << j) <= n; ++i){
                st[j][i] = max(st[j-1][i], st[j-1][i + (1LL << (j-1))]);
            }
        }
    }

    int query(int ql,int qr){
        if(ql > qr) return -LINF;
        int j = 63 - __builtin_clzll(qr - ql + 1);
        return max(st[j][ql], st[j][qr - (1LL << j) + 1]);
    }

};
// Main Function
void solve() {
    int n,k,x; cin>>n>>k>>x;
    vi a(n+1); rep(i,1,n) cin>>a[i];
    vector dp(x+1,vi(n+1,-LINF));
    dp[0][0] = 0;
    SegTree st;
    rep(taken,1,x){
        st.init(dp[taken-1]);
        rep(i,1,n){
            dp[taken][i] = st.query(max(0LL,i-k),i-1)+a[i];
        }
    }
    int ans = -1;
    rep(i,n-k+1,n) ans = max(ans,dp[x][i]);
    cout<<(ans<0?-1:ans)<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}   