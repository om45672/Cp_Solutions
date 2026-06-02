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

// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    fr(i, n) cin >> a[i];
    fr(i, m) cin >> b[i];

    sort(all(a));
    sort(all(b));
    int na = n / 2;
    int nb = m / 2;
    vi ga(na + 1), gb(nb + 1);
    rep(i,1,na) {
        ga[i] = a[n - i] - a[i - 1];
    }
    rep(i,1,nb) {
        gb[i] = b[m - i] - b[i - 1];
    }
    vector<int> pa(na + 1), pb(nb + 1);
    rep(i,1,na) pa[i] = pa[i - 1] + ga[i];
    rep(i,1,nb) pb[i] = pb[i - 1] + gb[i];
    vector<int> ans;

    for (int k = 1;; k++) {

        int L = max({0LL,
                     k - nb,
                     2 * k - m});

        int R = min({k,
                     na,
                     n - k});

        if (L > R) break;

        auto val = [&](int x) ->int {
            return pa[x] + pb[k - x];
        };

        int lo = L, hi = R;

        while (lo < hi) {
            int mid = (lo + hi) >> 1;

            int d;

            if (mid + 1 > na) {
                d = -(int)4e18;
            } else if (k - mid > nb) {
                d = (int)4e18;
            } else {
                d = ga[mid + 1] - gb[k - mid];
            }

            if (d >= 0)
                lo = mid + 1;
            else
                hi = mid;
        }

        int bestx = lo;
        int best = val(bestx);

        if (bestx - 1 >= L)
            best = max(best,val(bestx - 1));

        if (bestx + 1 <= R)
            best = max(best,val(bestx + 1));

        ans.pb(best);
    }

    cout << sz(ans) << '\n';
    fr(i, sz(ans)) cout << ans[i] << " \n"[i == sz(ans) - 1];
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}