#include<bits/stdc++.h>
using namespace std;
#define int long long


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
const int MAXN = 70;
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
using ull = unsigned long long;

void solve(){
    sieve();
    int n; cin>>n;
    vector<int> a(n);
    for(auto& it: a) cin>>it;
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    unordered_map<int,ull> rnd;
    for(auto& it: primes){
        rnd[it] = rng();
    }
    vector<ull> vals(n);
    for(int i=0;i<n;++i){
        int x = a[i];
        ull curr = 0;
        for(auto& it: primes){
            int cnt = 0;
            while(x%it==0){
                x/=it;
                cnt^=1;
            }
            if(cnt) curr^=rnd[it];
        }
        vals[i] = curr;
    }
    const int B = 64;
    vector<ull> basis(B,0);
    auto insert_basis = [&](ull x){
        for(int i=B-1;i>=0;--i){
            if(((x>>i)&1)==0) continue;
            if(!basis[i]){
                basis[i] = x;
                return true;
            }
            x^=basis[i];
        }
        return false;
    };
    int rank = 0;
    for(auto& it: vals) if(insert_basis(it)) rank++;
    int ans = modpow(2LL,n-rank,MOD);
    ans = (ans-1+MOD)%MOD;
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}