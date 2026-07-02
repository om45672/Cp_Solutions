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
const int mod = MOD;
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
struct mint{
    int x;
 
    mint (){ x = 0;}
    mint (int32_t xx){ x = xx % mod; if (x < 0) x += mod;}
    mint (long long xx){ x = xx % mod; if (x < 0) x += mod;}
 
    int val(){
        return x;
    }
    mint &operator++(){
        x++;
        if (x == mod) x = 0;
        return *this;
    }
    mint &operator--(){
        if (x == 0) x = mod;
        x--;
        return *this;
    }
    mint operator++(int32_t){
        mint result = *this;
        ++*this;
        return result;
    }
    
    mint operator--(int32_t){
        mint result = *this;
        --*this;
        return result;
    }
    mint& operator+=(const mint &b){
        x += b.x;
        if (x >= mod) x -= mod;
        return *this;
    }
    mint& operator-=(const mint &b){
        x -= b.x;
        if (x < 0) x += mod;
        return *this;
    }
    mint& operator*=(const mint &b){
        long long z = x;
        z *= b.x;
        z %= mod;
        x = (int)z;
        return *this;
    }
    mint operator+() const {
        return *this;
    }
    mint operator-() const {
        return mint() - *this;
    }
    mint operator/=(const mint &b){
        return *this = *this * b.inv();
    }
    mint power(long long n) const {
        mint ok = *this, r = 1;
        while (n){
            if (n & 1){
                r *= ok;
            }
            ok *= ok;
            n >>= 1;
        }
        return r;
    }
    mint inv() const {
        return power(mod - 2);
    }
    friend mint operator+(const mint& a, const mint& b){ return mint(a) += b;}
    friend mint operator-(const mint& a, const mint& b){ return mint(a) -= b;}
    friend mint operator*(const mint& a, const mint& b){ return mint(a) *= b;}
    friend mint operator/(const mint& a, const mint& b){ return mint(a) /= b;}
    friend bool operator==(const mint& a, const mint& b){ return a.x == b.x;}
    friend bool operator!=(const mint& a, const mint& b){ return a.x != b.x;}
    mint power(mint a, long long n){
        return a.power(n);
    }
    friend ostream &operator<<(ostream &os, const mint &m) {
        os << m.x;
        return os;
    }
    explicit operator bool() const {
        return x != 0;
    }
};
 
struct factorials{
    int n;
    vector <mint> ff, iff;
    
    factorials(int nn){
        n = nn;
        ff.resize(n + 1);
        iff.resize(n + 1);
        
        ff[0] = 1;
        for (int i = 1; i <= n; i++){
            ff[i] = ff[i - 1] * i;
        }
        
        iff[n] = ff[n].inv();
        for (int i = n - 1; i >= 0; i--){
            iff[i] = iff[i + 1] * (i + 1);
        }
    }
    
    mint C(int n, int r){
        if (n == r) return mint(1);
        if (n < 0 || r < 0 || r > n) return mint(0);
        return ff[n] * iff[r] * iff[n - r];
    }
    
    mint P(int n, int r){
        if (n < 0 || r < 0 || r > n) return mint(0);
        return ff[n] * iff[n - r];
    }
    
    mint solutions(int n, int r){
        return C(n + r - 1, n - 1);
    }
    
    mint catalan(int n){
        return ff[2 * n] * iff[n] * iff[n + 1];
    }
};
 
const int PRECOMP = 3e6 + 69;
factorials F(PRECOMP);

namespace nt {

using ll = long long;

// --------------------------------------------------
// Miller–Rabin for 64-bit integers
// --------------------------------------------------
ll modmul(ll a, ll b, ll m=MOD){
    __int128 r = (__int128)a * b;
    return (ll)(r % m);
}

ll power(ll a, ll d, ll m=MOD){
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
        ll x = power(a, d, n);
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
// --------------------------------------------------
// Fast power + modular inverse (prime mod)
// --------------------------------------------------
ll modinv(ll a, ll m = MOD){
    return power(a, m - 2, m);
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


} // namespace nt
using namespace nt;

// Main Function
void solve() {
    int x, y;
    cin >> x >> y;
    mint total = mint(2).power(y - 1);
    while(x>1){
        int p = spf[x];
        int cnt = 0;
        while(x%p==0){
            cnt++;
            x /= p;
        }
        total *= F.C(y + cnt - 1, y - 1);
    }
    print(total);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    sieve();
    while (_-- > 0) solve();
    return 0;
}