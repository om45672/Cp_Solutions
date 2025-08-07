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
#define print(x) cout<<x<<endl; return;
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

void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

ll power(ll a, ll b, ll m = MOD) {
    ll res = 1;
    while (b) {
        if (b & 1) res = res * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return res;
}

ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }
ll lcm(ll a, ll b) { return (a / gcd(a, b)) * b; }
ll mod_inv(ll a, ll m = MOD) { return power(a, m - 2, m); }

bool is_prime(ll n) {
    if (n < 2) return false;
    for (ll i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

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

int do_something(int x, int y, vi& diff, vi& a, vi& b) {
    int ini = diff[x] + diff[y];
    int fin = llabs(a[x] - b[y]) + llabs(a[y] - b[x]);
    return max(fin, ini) - ini;
}

template <typename T> void sort_asc(vector<T> &v) { sort(all(v)); }
template <typename T> void sort_desc(vector<T> &v) { sort(rall(v)); }

void solve() {
    int n, k; cin >> n >> k;
    vi a(n), b(n);
    for (auto& it : a) cin >> it;
    for (auto& it : b) cin >> it;

    int total = 0;
    vi diff(n);
    for (int i = 0; i < n; ++i) {
        diff[i] = llabs(a[i] - b[i]);
        total += diff[i];
    }

    int best = LINF;
    vi idx(n);
    iota(all(idx), 0);

    auto t = [&](auto comp) {
        sort(all(idx), comp);
        for (int i = 0; i + 1 < n; ++i) {
            int g = do_something(idx[i], idx[i+1], diff, a, b);
            best = min(best, g);
        }
    };
    // charo possible tarike se sort and check
    t([&](int i, int j) { return a[i] < a[j]; });
    t([&](int i, int j) { return b[i] < b[j]; });
    t([&](int i, int j) { return a[i] + b[i] < a[j] + b[j]; });
    t([&](int i, int j) { return a[i] - b[i] < a[j] - b[j]; });

    if (best == LINF || best < 0) best = 0;
    cout << (total + best) <<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}