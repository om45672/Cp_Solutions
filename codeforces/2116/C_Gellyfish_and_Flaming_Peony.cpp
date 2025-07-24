#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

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

template<typename T> void _print(const T &x);template<typename T, typename U> void _print(const pair<T, U> &p);
template<typename T> void _print(const vector<T> &v);template<typename T> void _print(const set<T> &s);
template<typename T, typename U> void _print(const map<T, U> &m);template<typename T> void _print(const T &x) { cerr << x; }
template<typename T, typename U> void _print(const pair<T, U> &p) { cerr << "{"; _print(p.first); cerr << ", "; _print(p.second); cerr << "}"; }
template<typename T> void _print(const vector<T> &v) { cerr << "[ "; for (const auto &x : v) { _print(x); cerr << " "; } cerr << "]"; }
template<typename T> void _print(const set<T> &s) { cerr << "{ "; for (const auto &x : s) { _print(x); cerr << " "; } cerr << "}"; }
template<typename T, typename U> void _print(const map<T, U> &m) { cerr << "{\n"; for (const auto &p : m) { cerr << "  "; _print(p); cerr << "\n"; } cerr << "}"; }
#define debug(x) cerr << #x << " = "; _print(x); cerr << "\n"

// Fast I/O
void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

// GCD
ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }

// Globals
int gc;
int n;
vector<int> a;
vector<vi> dp;

// Recursive DP
int f(int idx = 0, int g = 0) {
    if (idx == n) {
        return (g == gc ? 0 : INF);
    }
    if (dp[idx][g] != -1) return dp[idx][g];

    int nt = f(idx + 1, g);
    int t = 1 + f(idx + 1, gcd(g, a[idx]));

    return dp[idx][g] = min(nt, t);
}

// Main Solve Function
void solve() {
    cin >> n;
    gc = 0;
    a.resize(n);
    for (auto &x : a) {
        cin >> x;
        gc = gcd(gc, x);
    }

    int cnt = count(all(a), gc);
    if (cnt) {
        print(n - cnt)
    }

    dp.assign(n + 1, vi(5005, -1));
    int ops = f(0, 0);
    cout << (n - 2 + ops) << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}
