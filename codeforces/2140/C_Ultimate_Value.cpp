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
struct SegmentTree {
    int n;
    vector<int> arr;
    vector<int> tmin, tmax;

    SegmentTree(const vector<int>& input) {
        n = input.size();
        arr = input;
        tmin.resize(4 * n);
        tmax.resize(4 * n);
        build(1, 0, n - 1);
    }

    void build(int v, int tl, int tr) {
        if (tl == tr) {
            tmin[v] = tmax[v] = arr[tl];
        } else {
            int tm = (tl + tr) / 2;
            build(v * 2, tl, tm);
            build(v * 2 + 1, tm + 1, tr);
            tmin[v] = min(tmin[v * 2], tmin[v * 2 + 1]);
            tmax[v] = max(tmax[v * 2], tmax[v * 2 + 1]);
        }
    }

    int queryMin(int v, int tl, int tr, int l, int r) {
        if (l > r) return INT_MAX;
        if (l == tl && r == tr) return tmin[v];
        int tm = (tl + tr) / 2;
        return min(queryMin(v * 2, tl, tm, l, min(r, tm)),
                   queryMin(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r));
    }

    int queryMax(int v, int tl, int tr, int l, int r) {
        if (l > r) return INT_MIN;
        if (l == tl && r == tr) return tmax[v];
        int tm = (tl + tr) / 2;
        return max(queryMax(v * 2, tl, tm, l, min(r, tm)),
                   queryMax(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r));
    }

    void update(int v, int tl, int tr, int pos, int new_val) {
        if (tl == tr) {
            tmin[v] = tmax[v] = new_val;
        } else {
            int tm = (tl + tr) / 2;
            if (pos <= tm)
                update(v * 2, tl, tm, pos, new_val);
            else
                update(v * 2 + 1, tm + 1, tr, pos, new_val);
            tmin[v] = min(tmin[v * 2], tmin[v * 2 + 1]);
            tmax[v] = max(tmax[v * 2], tmax[v * 2 + 1]);
        }
    }

    int getMin(int l, int r) { return queryMin(1, 0, n - 1, l, r); }
    int getMax(int l, int r) { return queryMax(1, 0, n - 1, l, r); }
    void modify(int pos, int new_val) { update(1, 0, n - 1, pos, new_val); }
};
// Global

// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    fr(i,n) cin>>a[i];
    int fa = 0;
    fr(i,n){
        if(i&1) fa-=a[i];
        else fa+=a[i];
    }
    pii odd={-1,-1},even={-1,-1};
    fr(i,n){
        if(i&1){
            if(even.ff==-1) even.ff = i;
            even.ss = i;
        }
        else{
            if(odd.ff==-1) odd.ff = i;
            odd.ss = i;
        }
    }
    int delta = max({0LL,odd.ss-odd.ff,even.ss-even.ff});
    pii ans = {-LINF,-LINF};
    fr(i,n){
        if(i%2==0){
            if(ans.ss!=-LINF)
            delta = max(delta,ans.ss+i-2LL*a[i]);
        }
        else{
            if(ans.ff!=-LINF)
            delta = max(delta,ans.ff+i+2LL*a[i]);
        }
        if(i&1) ans.ss = max(ans.ss,2LL*a[i]-i);
        else ans.ff = max(ans.ff,-2LL*a[i]-i);
    }
    cout<<fa+delta<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-->0) solve();
    return 0;
}