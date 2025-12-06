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
#define fr(i,n) for(int i=0;i<(n);++i)
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)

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

// Global


// Main Function
void solve() {
    int n;
        int m, p;
        cin >> n >> m >> p;
        int q = power(m % p, p - 2, p);
        int maxPow = n;
        vector<int> powq(maxPow + 1);
        powq[0] = 1 % p;
        for(int i = 1; i <= maxPow; ++i) powq[i] = ( (__int128)powq[i-1] * q ) % p;
        vector<int> pref_q(maxPow + 1), pref_tq(maxPow + 1);
        pref_q[0] = powq[0];
        pref_tq[0] = 0;
        for(int i = 1; i <= maxPow; ++i){
            pref_q[i] = pref_q[i-1] + powq[i];
            if(pref_q[i] >= p) pref_q[i] -= p;
            pref_tq[i] = pref_tq[i-1] + ( (__int128)i * powq[i] ) % p;
            if(pref_tq[i] >= p) pref_tq[i] -= p;
        }
        auto range_sum_q = [&](int L, int R)->int{
            if(L > R) return 0;
            int res = pref_q[R];
            if(L > 0){ res -= pref_q[L-1]; if(res < 0) res += p; }
            return res;
        };
        auto range_sum_tq = [&](int L, int R)->int{
            if(L > R) return 0;
            int res = pref_tq[R];
            if(L > 0){ res -= pref_tq[L-1]; if(res < 0) res += p; }
            return res;
        };
        int A = 0, B = 0, Csum = 0;
        for(int s = 2; s <= 2 * n; ++s){
            int low = max(1LL, s - n);
            int high = min(n, s / 2);
            if(low > high) continue;
            int Tval = (s + 1) / 2;
            int f_max = Tval - low;
            int f_min = Tval - high;
            if(f_min < 0) f_min = 0;
            if(f_max < 0) continue;
            if(f_max > maxPow) f_max = maxPow;
            int S1 = range_sum_q(f_min, f_max);
            int S_t = range_sum_tq(f_min, f_max);
            int term = ( (2 % p) * S_t ) % p;
            int mul = ((2LL * f_min - 1) % p + p) % p;
            int term2 = ( (__int128)mul * S1 ) % p;
            int S2 = term - term2;
            S2 %= p; if(S2 < 0) S2 += p;

            A += S1; if(A >= p) A -= p;
            int s1sq = ( (__int128)S1 * S1 ) % p;
            B += s1sq; if(B >= p) B -= p;
            Csum += S2; if(Csum >= p) Csum -= p;
        }
        int A2 = ( (__int128)A * A ) % p;
        int ans = (A2 - B + Csum) % p;
        if(ans < 0) ans += p;
        cout<<ans<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-->0) solve();
    return 0;
}