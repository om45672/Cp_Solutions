#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;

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

// Debug printers
template<typename T> void _print(const T &x);template<typename T, typename U> void _print(const pair<T, U> &p);
template<typename T> void _print(const vector<T> &v);template<typename T> void _print(const set<T> &s);
template<typename T, typename U> void _print(const map<T, U> &m);template<typename T> void _print(const T &x) { cerr << x; }
template<typename T, typename U> void _print(const pair<T, U> &p) { cerr << "{"; _print(p.first); cerr << ", "; _print(p.second); cerr << "}"; }
template<typename T> void _print(const vector<T> &v) { cerr << "[ "; for (const auto &x : v) { _print(x); cerr << " "; } cerr << "]"; }
template<typename T> void _print(const set<T> &s) { cerr << "{ "; for (const auto &x : s) { _print(x); cerr << " "; } cerr << "}"; }
template<typename T, typename U> void _print(const map<T, U> &m) { cerr << "{\n"; for (const auto &p : m) { cerr << "  "; _print(p); cerr << "\n"; } cerr << "}"; }
#define debug(x) cerr << #x << " = "; _print(x); cerr << "\n"

// Math helpers
ll power(ll a, ll b, ll m = MOD) { ll res=1; while(b){ if(b&1) res=res*a%m; a=a*a%m; b>>=1;} return res; }
ll gcd(ll a, ll b){ return b ? gcd(b, a%b) : a; }
ll lcm(ll a, ll b){ return (a/gcd(a,b))*b; }
ll mod_inv(ll a, ll m = MOD){ return power(a, m-2, m); }
bool is_prime(ll n){ if(n<2) return 0; for(ll i=2;i*i<=n;i++) if(n%i==0) return 0; return 1; }

// --------------------- NEW LIGHTWEIGHT FACTORIZATION ---------------------

vector<int> primes;

void build_primes() {
    int N = 40000;                        // sqrt(1.5e7)
    vector<bool> isprime(N+1, true);
    isprime[0]=isprime[1]=false;
    for(int i=2;i*i<=N;i++){
        if(isprime[i]){
            for(int j=i*i;j<=N;j+=i) isprime[j]=false;
        }
    }
    for(int i=2;i<=N;i++)
        if(isprime[i]) primes.push_back(i);
}

vector<int> get_unique_primes(int x) {
    vector<int> res;
    for(int p : primes){
        if(1LL*p*p > x) break;
        if(x % p == 0){
            res.push_back(p);
            while(x % p == 0) x /= p;
        }
    }
    if(x > 1) res.push_back(x);
    return res;
}

// -------------------------------------------------------------------------

void solve() {
    int n; 
    cin >> n;

    vi a(n);
    int gc = 0;

    for (auto &it : a){
        cin >> it;
        gc = gcd(gc, it);
    }

    for (auto &it : a) it /= gc;

    unordered_map<int,int> freq;
    int maxi = 0;

    for (auto &it : a){
        if(it == 1) continue;
        vi arr = get_unique_primes(it);
        for (auto &p : arr){
            freq[p]++;
            maxi = max(maxi, freq[p]);
        }
    }

    if (maxi == 0) {
        cout << -1 << "\n";
        return;
    }

    cout << n - maxi << "\n";
}

signed main() {
    fastio();
    build_primes();
    int _ = 1;
    // cin >> _;
    while (_--) solve();
}
