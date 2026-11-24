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
    invar = a[i] - i*diff

    // can change k ele and just find the max subarray

    // brute force
        Loop on every poss diff and find max O(diff*n)

    // ans can always be atleast min(n,k+1)

    // if we somehow fix the diff we can find the max subarray using silding
   window

    a[i] - i*dff = a[j]-j*diff
    a[i]-a[j] = (i-j)*diff
    (a[i]-a[j])/(i-j) = diff

    a[i]-a[j] % (i-j) = 0

    by piegon hold ai and aj must be in less than 2*k dist
*/
// Main Function
void solve() {
    int n, k;
    cin >> n >> k;
    vi a(n);
    fr(i, n) cin >> a[i];

    int ans = min(n, 2 + k);
    if (ans == n) print(ans);

    vector<pair<int32_t, int32_t>> diff;
    map<pii, int> vis;

    fr(i, n) {
        diff.clear();
        int lim = min(n - 1, i + 2 * k);
        rep(j, i + 1, lim) {
            int num = a[j] - a[i];
            int den = j - i;
            if (num % den == 0) {
                diff.eb(num / den, j);
            }
        }
        sort(all(diff));
        int m = sz(diff);
        int idx = 0;
        while (idx < m) {
            int nxt = idx;
            while (nxt < m and diff[nxt].ff == diff[idx].ff) ++nxt;
            int freq = nxt - idx;
            int d = diff[idx].ff;
            if (freq < k) {
                int c = 0;
                for (int t = idx; t < nxt; ++t) {
                    int j = diff[t].ss;
                    if ((j - i) - (c + 1) <= k) ++c;
                    else break;
                }
                ans = max(ans, min(n, 1 + c + k));
            } else {
                int b = a[i] - i * d;
                auto it = vis.find({d, b});
                if (it == vis.end() || it->ss <= i) {
                    int l = i, r = i, miss = 0, consec = 0;
                    while (r < n) {
                        if (a[r] != b + r * d) {
                            ++miss;
                            ++consec;
                            if (consec > k) break;
                            while (miss > k) {
                                if (a[l] != b + l * d) --miss;
                                ++l;
                            }
                        } else {
                            consec = 0;
                        }
                        if (l == i) {
                            ans = max(ans, (r - l + 1) + min(i, k - miss));
                        } else {
                            ans = max(ans, r - l + 1);
                        }
                        ++r;
                    }
                    if (r > lim + 1) vis[{d, b}] = r;
                }
            }
            idx = nxt;
        }
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}