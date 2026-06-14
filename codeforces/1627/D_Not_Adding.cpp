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
using u128 = __uint128_t;
using ll = long long;

// ---------- modular arithmetic ----------
ll mod_mul(ll a, ll b, ll mod) {
    return (u128)a * b % mod;
}

ll mod_pow(ll a, ll d, ll mod) {
    ll res = 1;
    while (d) {
        if (d & 1) res = mod_mul(res, a, mod);
        a = mod_mul(a, a, mod);
        d >>= 1;
    }
    return res;
}

// ---------- Miller Rabin ----------
bool isPrime(ll n) {
    if (n < 2) return false;
    for (ll p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29})
        if (n % p == 0) return n == p;

    ll d = n - 1, s = 0;
    while ((d & 1) == 0) d >>= 1, s++;

    // deterministic bases for 64-bit
    for (ll a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        if (a % n == 0) continue;
        ll x = mod_pow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mod_mul(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

// ---------- Pollard Rho ----------
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

ll f(ll x, ll c, ll mod) {
    return (mod_mul(x, x, mod) + c) % mod;
}

ll pollard(ll n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;

    ll x = uniform_int_distribution<ll>(2, n - 2)(rng);
    ll y = x;
    ll c = uniform_int_distribution<ll>(1, n - 1)(rng);
    ll d = 1;

    while (d == 1) {
        x = f(x, c, n);
        y = f(y, c, n);
        y = f(y, c, n);
        d = gcd(llabs(x - y), n);
    }
    return (d == n ? pollard(n) : d);
}

// ---------- factorization ----------
void factor(ll n, map<ll,int> &mp) {
    if (n == 1) return;
    if (isPrime(n)) {
        mp[n]++;
    } else {
        ll d = pollard(n);
        factor(d, mp);
        factor(n / d, mp);
    }
}

// ---------- generate all divisors ----------
void gen_divisors(vector<pair<ll,int>> &fac, int idx, ll cur, vector<ll> &divs) {
    if (idx == (int)fac.size()) {
        divs.push_back(cur);
        return;
    }
    auto [p, cnt] = fac[idx];
    for (int i = 0; i <= cnt; i++) {
        gen_divisors(fac, idx + 1, cur, divs);
        cur *= p;
    }
}

vector<ll> get_divisors(ll n) {
    map<ll,int> mp;
    factor(n, mp);

    vector<pair<ll,int>> fac(mp.begin(), mp.end());
    vector<ll> divs;
    gen_divisors(fac, 0, 1, divs);

    sort(divs.begin(), divs.end());
    return divs;
}
const int N = 1e6 + 5;
int vis[N];
int n;
vi a;
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    memset(vis, 0, sizeof vis);
    int maxi = 0;
    fr(i,n){
        cin >> a[i];
        vis[a[i]] = 1;
        maxi = max(maxi, a[i]);
    }
    int ans = 0;
    rep(i,1,maxi){
        if(vis[i])
            continue;
        int g = 0;
        for (int j = i; j <= maxi;j+=i){
            if(vis[j])
                g = gcd(g, j);
        }
        if(g==i)
            ans++;
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}