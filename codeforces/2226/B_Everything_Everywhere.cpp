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
struct Sparse {
    int n, LG;
    vector<vector<int>> mx, mn, gc;
    vector<int> lg;

    Sparse(int n) : n(n) {}

    void build(vector<int>& a) {
        LG = __lg(n) + 1;

        mx.assign(LG, vector<int>(n));
        mn.assign(LG, vector<int>(n));
        gc.assign(LG, vector<int>(n));
        lg.resize(n + 1);

        for (int i = 2; i <= n; i++)
            lg[i] = lg[i / 2] + 1;

        for (int i = 0; i < n; i++) {
            mx[0][i] = mn[0][i] = gc[0][i] = a[i];
        }

        for (int k = 1; k < LG; k++) {
            for (int i = 0; i + (1 << k) <= n; i++) {
                mx[k][i] = max(mx[k-1][i], mx[k-1][i + (1<<(k-1))]);
                mn[k][i] = min(mn[k-1][i], mn[k-1][i + (1<<(k-1))]);
                gc[k][i] = __gcd(gc[k-1][i], gc[k-1][i + (1<<(k-1))]);
            }
        }
    }

    int getMax(int l, int r) {
        int k = lg[r - l + 1];
        return max(mx[k][l], mx[k][r - (1<<k) + 1]);
    }

    int getMin(int l, int r) {
        int k = lg[r - l + 1];
        return min(mn[k][l], mn[k][r - (1<<k) + 1]);
    }

    int getGCD(int l, int r) {
        int k = lg[r - l + 1];
        return __gcd(gc[k][l], gc[k][r - (1<<k) + 1]);
    }
};

// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    fr(i, n) cin >> a[i];

    Sparse st(n);
    st.build(a);

    int ans = 0;
    for (int i = 0; i < n;++i){
        int low = i + 1, high = n - 1;
        while(low<=high){
            int mid = (low + high) >> 1;
            int diff = st.getMax(i, mid) - st.getMin(i, mid);
            int gc = st.getGCD(i, mid);
            if(diff==gc){
                ans++;
                break;
            } else if(diff>gc)
                high = mid - 1;
            else
                low = mid + 1;
        }
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}