#include <bits/stdc++.h>
using namespace std;

// Aliases
using ll = long long;
using ld = long double;
using pii = pair<ll, ll>;
using pll = pair<ll, ll>;
using vi = vector<ll>;
using vll = vector<ll>;

// Constants
const ll MOD = 1e9 + 7;
const ll INF = 1e9;
const ll LINF = 1e18;

// Macros
#define fastio() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define ff first
#define ss second
#define sz(x) (ll)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"

// Debugging
#ifdef LOCAL
    #define debug(x) cerr << #x << " = " << (x) << '\n';
#else
    #define debug(x)
#endif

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
vector<ll> sieve(ll n) {
    vector<ll> primes(n + 1, 1), res;
    primes[0] = primes[1] = 0;
    for (ll i = 2; i * i <= n; i++) {
        if (primes[i]) {
            for (ll j = i * i; j <= n; j += i) primes[j] = 0;
        }
    }
    for (ll i = 2; i <= n; i++)
        if (primes[i]) res.pb(i);
    return res;
}

const ll MAXN = 1'000'000;
ll k;
vector<ll> spf(MAXN + 1);

void pre() {
    for (ll i = 2; i <= MAXN; ++i) spf[i] = i;
    for (ll i = 2; i * i <= MAXN; ++i) {
        if (spf[i] == i) {
            for (ll j = i * i; j <= MAXN; j += i)
                if (spf[j] == j)
                    spf[j] = i;
        }
    }
}

map<ll, ll> get_map(ll x) {
    map<ll, ll> mpp;
    while (x > 1) {
        mpp[spf[x]]++;
        x /= spf[x];
    }
    return mpp;
}

pii get_red_and_com(ll x) {
    map<ll, ll> mpp = get_map(x);
    ll red = 1;
    ll com = 1;
    for (auto& it : mpp) {
        ll rtime = it.second % k;
        ll ctime = (k - rtime) % k;
        for (ll i = 0; i < rtime; ++i) red *= it.first;
        for (ll i = 0; i < ctime; ++i) com *= it.first;
    }
    return {red, com};
}

// Main Function
void solve() {
    ll n; cin >> n >> k;
    vi a(n);
    unordered_map<ll, ll> freq;
    ll ans = 0;
    for (ll i = 0; i < n; ++i) {
        cin >> a[i];
        auto [red, comp] = get_red_and_com(a[i]);
        ans += freq[comp];
        freq[red]++;
    }
    cout << ans << '\n';
}

int main() {
    fastio();
    ll t = 1;
    // cin >> t;
    pre();
    while (t--) solve();
    return 0;
}