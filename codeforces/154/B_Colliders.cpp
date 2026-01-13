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
#define print(x) do{ cout << x << endl; return; } while(0)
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
vi factorize(ll x){
    vi f;
    while(x > 1){
        ll p = spf[x], c = 0;
        while(x % p == 0) x /= p, c++;
        f.push_back(p);
    }
    return f;
}

// --------------------------------------------------
// Euler Totient
// --------------------------------------------------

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
    int n,m; cin>>n>>m;
    vi pos(n+1,0);
    vector<set<int>> fac(n+1);
    fr(j,m){
        char c; int i;
        cin>>c>>i;
        vi f = factorize(i);
        if(c=='+'){
            if(pos[i]) cout<<"Already on"<<endl;
            else{
                int con = -1;
                for(auto& it: f){
                    if(fac[it].empty()) continue;
                    con = *fac[it].begin();
                    break;
                }
                if(con==-1){
                    for(auto& it: f){
                        fac[it].insert(i);
                    }
                    cout<<"Success"<<endl;
                    pos[i] = 1;
                }
                else{
                    cout<<"Conflict with "<<con<<endl;
                }
            }
        }
        else{
            if(!pos[i]) cout<<"Already off"<<endl;
            else{
                for(auto& it: f) fac[it].erase(i);
                pos[i] = 0;
                cout<<"Success"<<endl;
            }
        }
    }
}

signed main() {
    sieve();
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}