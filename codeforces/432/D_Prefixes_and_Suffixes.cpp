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
#define print(x)           \
    do                     \
    {                      \
        cout << x << endl; \
        return;            \
    } while (0)
#define OmPatel()            \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i, n) for (int i = 0; i < (n); ++i)
#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)

// Global
vi get_pi(string &s)
{
    int n = sz(s);
    vi pi(n);
    int len = 0, i = 1;
    while (i < n)
    {
        if (s[i] == s[len])
        {
            len++;
            pi[i++] = len;
        }
        else
        {
            if (len != 0)
                len = pi[len - 1];
            else
                pi[i++] = 0;
        }
    }
    return pi;
}
// Main Function
void solve()
{
    string s;
    cin >> s;
    int n = sz(s);
    auto pi = get_pi(s);
    vi suffs;
    int k = pi[n - 1];
    while (k > 0)
    {
        suffs.pb(k);
        k = pi[k - 1];
    }
    reverse(all(suffs));
    vi cnt(n + 1);
    fr(i, n) cnt[pi[i]]++;
    per(i, n - 1, 1) cnt[pi[i - 1]] += cnt[i];
    rep(i, 1, n) cnt[i]++;
    cout << sz(suffs) + 1 << endl;
    for (auto &it : suffs)
    {
        cout << it << " " << cnt[it] << endl;
    }
    cout << sz(s) << " " << 1 << endl;
}

signed main()
{
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0)
        solve();
    return 0;
}