#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

// Aliases
using ll = long long;
using vi = vector<int>;
using pii = pair<int, int>;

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
#define ff first
#define ss second

// Fast I/O
void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

// Solve Function
void solve() {
    int n, k;
    cin >> n >> k;
    vi a(n);
    map<int, int> mpp;

    for (auto &it : a) {
        cin >> it;
        int rem = (k - it % k) % k;
        if (rem != 0) mpp[rem]++;
    }

    int ans = 0;
    for (auto [rem, freq] : mpp) {
        int time = (freq - 1) * k + rem + 1;
        ans = max(ans, time);
    }

    cout<<ans<<endl;
}

signed main() {
    OmPatel();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
