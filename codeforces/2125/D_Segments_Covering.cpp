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
const int MOD = 998244353;
const int INF = 1e9;
const ll LINF = 1e18;

// Macros
#define print(x) cout << x << endl; return;
#define fastio() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace
#define mp make_pair
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"

// Debug utilities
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

// Power Function (Modular Exponentiation)
ll power(ll a, ll b, ll m = MOD) {
    ll res = 1;
    while (b) {
        if (b & 1) res = res * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return res;
}

// GCD
ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }

// LCM
ll lcm(ll a, ll b) { return (a / gcd(a, b)) * b; }

// Inverse Modulo
ll mod_inv(ll a, ll m = MOD) { return power(a, m - 2, m); }

// Prime Check
bool is_prime(ll n) {
    if (n < 2) return false;
    for (ll i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

// Sieve of Eratosthenes
vector<int> sieve(int n) {
    vector<int> primes(n + 1, 1), res;
    primes[0] = primes[1] = 0;
    for (int i = 2; i * i <= n; i++) {
        if (primes[i]) {
            for (int j = i * i; j <= n; j += i) primes[j] = 0;
        }
    }
    for (int i = 2; i <= n; i++)
        if (primes[i]) res.pb(i);
    return res;
}

// Problem-specific globals
int n, m;
vector<vector<tuple<int, int, int, int>>> start; // r, p, q, id
vi dp;

int dfs(int i, const vector<int>& inv_not_taken) {
    if (i > m) return 1;
    if (dp[i] != -1) return dp[i];
    int res = 0;
    for (auto& [r, p, q, id] : start[i]) {
        int prob = p * mod_inv(q) % MOD;
        int not_prob = (1 - prob + MOD) % MOD;
        int contrib = prob * inv_not_taken[id] % MOD;
        int ways = dfs(r + 1, inv_not_taken);
        res = (res + contrib * ways % MOD) % MOD;
    }
    return dp[i] = res;
}

// Main function
void solve() {
    cin >> n >> m;
    start.assign(m + 2, {});
    vector<tuple<int, int, int>> segments;

    for (int i = 0; i < n; ++i) {
        int l, r, p, q;
        cin >> l >> r >> p >> q;
        start[l].pb({r, p, q, i});
        segments.pb({p, q, i});
    }

    int all = 1;
    vector<int> inv_not_taken(n);
    for (int i = 0; i < n; ++i) {
        auto [p, q, id] = segments[i];
        int prob = p * mod_inv(q) % MOD;
        int not_prob = (1 - prob + MOD) % MOD;
        inv_not_taken[i] = mod_inv(not_prob);
        all = all * not_prob % MOD;
    }

    dp.assign(m + 2, -1);
    int ans = dfs(1, inv_not_taken);
    ans = ans * all % MOD;
    cout << ans <<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_--) solve();
    return 0;
}
