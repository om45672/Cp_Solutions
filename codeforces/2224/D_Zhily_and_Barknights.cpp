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
const int mod = 998244353;
const int MOD = mod;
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
int power(int b, int e) {
    int res = 1;
    b %= MOD;
    while (e > 0) {
        if (e % 2 == 1) res = (res * b) % MOD;
        b = (b * b) % MOD;
        e /= 2;
    }
    return res;
}
int inv(int n) {
    return power(n, MOD - 2);
}
struct Fenwick {
    int n;
    vector<int> tree;
    Fenwick(int n) : n(n), tree(n + 1, 0) {}
    void update(int i, int delta) {
        for (; i <= n; i += i & -i) tree[i] += delta;
    }
    int query(int i) {
        int sum = 0;
        for (; i > 0; i -= i & -i) sum += tree[i];
        return sum;
    }
};
int get(vector<int>& arr) {
    int n = arr.size();
    if (n <= 1) return 0;
    vector<int> temp = arr;
    sort(all(temp));
    temp.erase(unique(all(temp)), temp.end());

    Fenwick ft(temp.size());
    int inv_count = 0;
    for (int i = 0; i < n; i++) {
        int rank = lower_bound(all(temp), arr[i]) - temp.begin() + 1;
        inv_count += (i - ft.query(rank));
        ft.update(rank, 1);
    }
    return inv_count;
}

void solve() {
    int n;
    cin >> n;

    vi a(n), b(n);
    fr(i,n) cin >> a[i];
    fr(i,n) cin >> b[i];

    if (n == 1)
        print(0);

    sort(all(b));
    vi arr;
    fr(i,n){
        fr(j,n){
            arr.pb(a[i] * b[j]);
        }
    }
    int inv_c = get(arr);
    int inv_a = get(a);
    int num = (inv_c % MOD - (n % MOD * (inv_a % MOD)) % MOD + MOD) % MOD;
    int den = (n % MOD * ((n - 1) % MOD)) % MOD;
    int ans = (num * inv(den)) % MOD;
    cout << ans << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}