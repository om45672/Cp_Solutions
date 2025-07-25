#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
#define int long long


template <typename T>
using ordered_multiset = tree<
    pair<T, int>,
    null_type,
    less<pair<T, int>>,
    rb_tree_tag,
    tree_order_statistics_node_update
>;

// Aliases
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;

// Constants
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;

// Macros
#define print(x) cout << x << endl; return;
#define fastio() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"

// Fast I/O
void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    vector<long long> a(m);
    for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());

    vector<long long> suf(m + 1, 0);
    for (int j = m - 1; j >= 0; --j)
        suf[j] = suf[j + 1] + a[j];

    int mid = lower_bound(a.begin(), a.end(), n - 1) - a.begin();

    long long ans = 0;
    for (int i = 0; i < m; ++i) {
        int l = lower_bound(a.begin() + i + 1, a.end(), n - a[i]) - a.begin();
        if (l >= m) continue;

        int A_lo = l;
        int A_hi = min(mid, m) - 1;
        if (A_lo <= A_hi) {
            int cntA = A_hi - A_lo + 1;
            long long sumAj = suf[A_lo] - suf[A_hi + 1];
            ans += cntA * (a[i] - n + 1) + sumAj;
        }

        int B_lo = max(l, mid);
        if (B_lo < m) {
            int cntB = m - B_lo;
            long long waysPerPair = min<long long>(a[i], n - 1);
            ans += cntB * waysPerPair;
        }
    }

    cout << (ans * 2) <<endl;
}




signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}
