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


namespace nt {

using ll = long long;
const ll MOD = 1e9 + 7;

// --------------------------------------------------
// gcd / lcm
// --------------------------------------------------
ll gcdll(ll a, ll b){ return b ? gcdll(b, a % b) : a; }
ll lcmll(ll a, ll b){ return a / gcdll(a, b) * b; }

// --------------------------------------------------
// Fast power + modular inverse (prime mod)
// --------------------------------------------------
ll modpow(ll a, ll b, ll m = MOD){
    ll r = 1;
    while(b){
        if(b & 1) r = (r * a) % m;
        a = (a * a) % m;
        b >>= 1;
    }
    return r;
}
ll modinv(ll a, ll m = MOD){
    return modpow(a, m - 2, m);
}

// --------------------------------------------------
// Sieve + SPF
// --------------------------------------------------
const int MAXN = 2000000;
int spf[MAXN + 1];
vector<int> primes;

void sieve(){
    for(int i = 2; i <= MAXN; i++){
        if(!spf[i]) spf[i] = i, primes.push_back(i);
        for(int p : primes){
            if(p > spf[i] || 1LL * p * i > MAXN) break;
            spf[p * i] = p;
        }
    }
}

// --------------------------------------------------
// Factorization using SPF
// --------------------------------------------------
vector<pair<ll,int>> factorize(ll x){
    vector<pair<ll,int>> f;
    while(x > 1){
        ll p = spf[x], c = 0;
        while(x % p == 0) x /= p, c++;
        f.push_back({p, c});
    }
    return f;
}

// --------------------------------------------------
// Euler Totient
// --------------------------------------------------
ll phi(ll n){
    ll r = n;
    for(auto &pr : factorize(n)){
        r -= r / pr.first;
    }
    return r;
}

// --------------------------------------------------
// nCr using factorials
// --------------------------------------------------
vector<ll> fact, invfact;

void init_factorials(int n){
    fact.assign(n+1, 1);
    invfact.assign(n+1, 1);

    for(int i = 1; i <= n; i++)
        fact[i] = fact[i-1] * i % MOD;

    invfact[n] = modinv(fact[n]);
    for(int i = n-1; i >= 0; i--)
        invfact[i] = invfact[i+1] * (i+1) % MOD;
}

ll nCr(int n, int r){
    if(r < 0 || r > n) return 0;
    return fact[n] * invfact[r] % MOD * invfact[n-r] % MOD;
}

// --------------------------------------------------
// Extended GCD + inverse for non-prime mod
// --------------------------------------------------
ll ext_gcd(ll a, ll b, ll &x, ll &y){
    if(b == 0){ x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = ext_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

ll modinv_general(ll a, ll m){
    ll x, y;
    ll g = ext_gcd(a, m, x, y);
    if(g != 1) return -1;
    x %= m;
    if(x < 0) x += m;
    return x;
}

// --------------------------------------------------
// Miller–Rabin for 64-bit integers
// --------------------------------------------------
ll modmul(ll a, ll b, ll m){
    __int128 r = (__int128)a * b;
    return (ll)(r % m);
}

ll modpow64(ll a, ll d, ll m){
    ll r = 1;
    while(d){
        if(d & 1) r = modmul(r, a, m);
        a = modmul(a, a, m);
        d >>= 1;
    }
    return r;
}

bool isprime(ll n){
    if(n < 2) return false;
    for(ll p : {2,3,5,7,11,13,17,19,23,29,31,37})
        if(n == p) return true;
        else if(n % p == 0) return false;

    ll d = n - 1, s = 0;
    while((d & 1) == 0) d >>= 1, s++;

    for(ll a : {2,325,9375,28178,450775,9780504,1795265022}){
        if(a % n == 0) continue;
        ll x = modpow64(a, d, n);
        if(x == 1 || x == n-1) continue;
        bool composite = true;
        for(int r = 1; r < s; r++){
            x = modmul(x, x, n);
            if(x == n-1){
                composite = false;
                break;
            }
        }
        if(composite) return false;
    }
    return true;
}

} // namespace nt
using namespace nt;

// Global


// Main Function
void solve() {
    int n; cin>>n;
    vi col(n+1,0);
    col[1] =1;
    for(int i=2;i<=n;++i){
        int maxi = 0;
        for(int j=1;j*j<=i;++j){
            if(i%j==0){
                maxi = max({maxi,col[i/j],col[j]});
            }
        }
        col[i] = maxi+1;
    }
    cout<<*max_element(all(col))<<endl;
    rep(i,1,n) cout<<col[i]<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-->0) solve();
    return 0;
}