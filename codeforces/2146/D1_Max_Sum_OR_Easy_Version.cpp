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
/*
does having l = 0 really helps??
-> to maximize the or
-> 
    when will two numbers give maximum or ???
    for A if we have two options B and C 
    why will we choose B and not C assuming A is > B,C
    will just revesing the numbers help 
    -> no, then what's the point of harder version then 


    the max bit we can play with is __lg(r)


the max we can achieve is r(r+1) 

    does sorting on the basis of most bits to less bits will do it though?


    it's always better to pair odd with evens 

    so for even numbers  , we will choose a odd number such that it will give max or

-> to maximize the minimum overlap 
-> 0 to r right
->  naive appaoch is that check all possible permuattion 
-> but will take n*n*n in dp though......

0000 0001 0010 0011 0100 0101 0110 0111 1000 1001
0111 1000 0101 0100 0011 0010 1001 0000 0001 0110

0111 1001 0111  0111 0111 0111 1111 0111 1001 1111

    if bitwise and ==0 or  == maxxx
    as long as ai&bi ==0 or will be maximized

    for each power of two reverse the numbers
*/

// Main Function

void solve() {
    int l,r; cin>>l>>r;
    int n = r;
    vector<int> a(n + 1, -1);
    while (n >= 0) {
        int k = 0;
        while ((1 << k) <= n) k++;
        int L = (1 << k) - 1 - n;
        for (int i = L; i <= n; i++)
            a[i] = (1 << k) - 1 - i;

        n = L - 1;
    }
    cout<<r*(r+1)<<endl;
    for (int i = 0; i <sz(a); i++) cout<<a[i]<<" "; cout<<endl;
}


signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-->0) solve();
    return 0;
}