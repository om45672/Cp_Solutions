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
int n;
vector<string> s(2);
int arr[2][100'005];
int dp[100'005][3];

int f(int idx=0, int mask=0){
    if(idx>=n) return 0;
    int &ans = dp[idx][mask];
    if(ans!=-1) return ans;
    ans = 0;

    int vt=0;

    if(mask==0){
        // ***
        if(idx+2<n) {
            vt = (arr[0][idx+1]+arr[0][idx+2]+arr[0][idx+3])/2 + (arr[1][idx+1]+arr[1][idx+2]+arr[1][idx+3])/2;
            ans = max(ans, vt + f(idx+3,0));
        }
        if(idx<n) {
            vt = (arr[1][idx+1]+arr[0][idx+2]+arr[0][idx+1])/2;
            ans = max(ans, vt + f(idx+1,1));
            vt = (arr[1][idx+1]+arr[1][idx+2]+arr[0][idx+1])/2;
            ans = max(ans, vt + f(idx+1,2));
        }
    }
    else if(mask==1){
        if(idx+3<n) {
            vt = (arr[0][idx+2]+arr[0][idx+3]+arr[0][idx+4])/2 + (arr[1][idx+1]+arr[1][idx+2]+arr[1][idx+3])/2;
            ans = max(ans, vt + f(idx+3,1));
        }
        if(idx+1<n) {
            vt = (arr[1][idx+1]+arr[1][idx+2]+arr[0][idx+2])/2;
            ans = max(ans, vt + f(idx+2,0));
        }
    }
    else if(mask==2){
        if(idx+3<n) {
            vt = (arr[1][idx+2]+arr[1][idx+3]+arr[1][idx+4])/2 + (arr[0][idx+1]+arr[0][idx+2]+arr[0][idx+3])/2;
            ans = max(ans, vt + f(idx+3,2));
        }
        if(idx+1<n) {
            vt = (arr[0][idx+1]+arr[0][idx+2]+arr[1][idx+2])/2;
            ans = max(ans, vt + f(idx+2,0));
        }
    }

    return ans;
}

// Main Function
void solve() {
    memset(dp,-1,sizeof(dp));
    cin>>n;
    fr(k,2){
        cin>>s[k];
        rep(i,0,n-1) arr[k][i+1] = (s[k][i]=='A');
    }
    cout<<f()<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-->0) solve();
    return 0;
}
