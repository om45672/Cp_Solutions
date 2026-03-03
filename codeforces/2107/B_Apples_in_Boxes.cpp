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
#define yes cout << "Jerry\n"
#define no cout << "Tom\n"
#define fr(i, n) for (int i = 0; i < (n); ++i)
#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)

// Global

// Main Function
void solve()
{
    int n, k;
    cin >> n >> k;
    vi a(n);
    int sum = 0;
    fr(i, n) cin >> a[i], sum += a[i];
    multiset<int> ms(all(a));
    int big = *ms.rbegin();
    ms.erase(ms.find(big));
    ms.insert(big - 1);
    int diff = *ms.rbegin() - *ms.begin();
    if (diff> k)
        yes;
    else if (sum&1)
        no;
    else
        yes;
}

signed main()
{
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0)
        solve();
    return 0;
}