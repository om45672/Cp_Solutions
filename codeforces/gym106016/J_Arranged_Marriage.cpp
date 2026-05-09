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
struct Sparse{
    int n;
    vector<vi> st;
    Sparse(vi& a){
        n = sz(a);
        int LOG = __lg(n) + 1;
        st.assign(LOG, vi(n));
        fr(i, n) st[0][i] = a[i];
        for (int k = 1; k < LOG;++k){
            for(int i=0;i+(1<<k)<=n;++i){
                st[k][i] = max(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }
    int get(int l,int r){
        int k = __lg(r - l + 1);
        return max(st[k][l], st[k][r - (1 << k) + 1]);
    }
};
// Main Function
void solve() {
    int n;
    cin >> n;
    vi b(n + 1), g(n + 1);
    for(int i = 1; i <= n; ++i) cin >> b[i];
    for(int i = 1; i <= n; ++i) cin >> g[i];
    vi pref_b(n + 1, 0), pref_D(n + 1, 0);
    map<int, vi> mpp;
    mpp[0].pb(0);
    
    for(int i = 1; i <= n; ++i) {
        pref_b[i] = pref_b[i - 1] + b[i];
        pref_D[i] = pref_D[i - 1] + b[i] - g[i];
        mpp[pref_D[i]].pb(i);
    }
    int ans = 0;
    for(auto& [val, vec] : mpp) {
        int cnt = vec.size();
        ans += cnt * (cnt - 1) / 2;
    }
    vi add(n + 1);
    for(int i = 1; i <= n; ++i) add[i] = b[i] + g[i];
    vi L(n + 1), R(n + 1);
    vi st;
    for(int i = 1; i <= n; ++i) {
        while(!st.empty() && add[st.back()] < add[i]) st.pop_back();
        L[i] = st.empty() ? 1 : st.back() + 1;
        st.pb(i);
    }
    st.clear();
    for(int i = n; i >= 1; --i) {
        while(!st.empty() && add[st.back()] <= add[i]) st.pop_back();
        R[i] = st.empty() ? n : st.back() - 1;
        st.pb(i);
    }
    for(int i = 1; i <= n; ++i) {
        int len_L = i - L[i] + 1;
        int len_R = R[i] - i + 1;

        if (len_L <= len_R) {
            for(int l = L[i]; l <= i; ++l) {
                int target = pref_b[l - 1] + add[i] - 1;
                int low = i, high = R[i], max_r = i - 1;
                while(low <= high) {
                    int mid = (low + high) / 2;
                    if(pref_b[mid] <= target) {
                        max_r = mid;
                        low = mid + 1;
                    } else {
                        high = mid - 1;
                    }
                }
                if (max_r >= i) {
                    int req = pref_D[l - 1];
                    if (mpp.count(req)) {
                        auto& vec = mpp[req];
                        int cnt = upper_bound(all(vec), max_r) - lower_bound(all(vec), i);
                        ans -= cnt;
                    }
                }
            }
        } else { 
            for(int r = i; r <= R[i]; ++r) {
                int target = pref_b[r] - add[i] + 1;
                int low = L[i], high = i, min_l = i + 1;
                
                while(low <= high) {
                    int mid = (low + high) / 2;
                    if(pref_b[mid - 1] >= target) {
                        min_l = mid;
                        high = mid - 1;
                    } else {
                        low = mid + 1;
                    }
                }
                if (min_l <= i) {
                    int req = pref_D[r];
                    if (mpp.count(req)) {
                        auto& vec = mpp[req];
                        int cnt = upper_bound(all(vec), i - 1) - lower_bound(all(vec), min_l - 1);
                        ans -= cnt;
                    }
                }
            }
        }
    }
    cout << ans << "\n";
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}