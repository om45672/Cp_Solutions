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
const int N = 200200;
const int LOG = 18;
int a[N];
int p[N];
int nxt[N];
int b[N][LOG];
int sparse[LOG][N];
int p2[N];
int n,m,q;

int getMin(int l,int r){
    int k = p2[r-l];
    return min(sparse[k][l],sparse[k][r-(1<<k)]);
}


// Main Function
void solve() {
    cin>>m>>n>>q;
    for(int i=0;i<m;++i){
        int x; cin>>x;
        p[x] = i;
    }
    for(int i=0;i<n;++i){
        int x;
        cin>>x;
        a[i] = p[x];
    }
    for(int i=0;i<m;++i){
        nxt[i] = n;
    }
    for(int i=0;i<=n;++i){
        for(int k=0;k<LOG;k++){
            b[i][k] = n;
        }
    }
    for(int i=n-1;i>=0;--i){
        int x = a[i];
        int y  = x+1;
        if(y==m) y=0;
        b[i][0] = nxt[y];
        nxt[x] = i;
    }
    for(int k=0;k<LOG-1;++k){
        for(int i=0;i<n;++i){
            int w = b[i][k];
            b[i][k+1]  =b[w][k];
        }
    }
    for(int i=0;i<n;++i){
        int x = i;
        for(int k=0;k<LOG;++k)
            if(((m-1)>>k)&1)
                x = b[x][k];
        sparse[0][i] = x;
    }
    for(int k=0;k<LOG-1;++k){
        for(int i=0;i+(1<<(k+1))<=n;++i){
            sparse[k+1][i] = min(sparse[k][i],sparse[k][i+(1<<k)]);
        }
    }
    for(int i=2;i<N;++i){
        p2[i] = p2[i/2]+1;
    }
    while(q--){
        int l,r; cin>>l>>r; l--;
        if(getMin(l,r)<r) cout<<"1";
        else cout<<"0";
    }
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-->0) solve();
    return 0;
}