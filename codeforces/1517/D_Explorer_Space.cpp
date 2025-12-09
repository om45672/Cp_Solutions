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
int dx[4] = {-1,1,0,0};
int dy[4] = {0,0,-1,1}; 

// Main Function
void solve() {
    int n,m,k; cin>>n>>m>>k;
    using T = tuple<int,int,int,int>;
    map<T,int> mpp;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m-1; j++) {
            int w;
            cin >> w;
            mpp[{i, j, i, j+1}] = w;
            mpp[{i, j+1, i, j}] = w;
        }
    }
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < m; j++) {
            int w;
            cin >> w;
            mpp[{i, j, i+1, j}] = w;
            mpp[{i+1, j, i, j}] = w;
        }
    }
    vector<vi> ans(n,vi(m,-1));
    if(k&1){
        for(auto& ii: ans) {
            for(auto& i: ii) cout<<i<<" ";
            cout<<endl;
        }
        return ;
    }
    int dp[501][501][11]; 
    memset(dp,-1,sizeof dp);
    auto get = [&](auto &&get,int x,int y,int steps)->int{
        if(steps==(k/2)) return 0;
        int &ans = dp[x][y][steps];
        if(ans!=-1) return ans;
        int best = LINF;
        fr(i,4){
            int nx = x+dx[i];
            int ny = y+dy[i];
            if(nx>=0 and nx<n and ny>=0 and ny<m){
                int& bore = mpp[make_tuple(x,y,nx,ny)];
                 best = min(best,get(get,nx,ny,1+steps)+bore);
            };
        }
        return ans=best;
    };
    fr(i,n) fr(j,m){
        int mini = 2*get(get,i,j,0);
        ans[i][j] = mini;
    }
    for(auto& it: ans){
        for(auto& i: it) cout<<i<<" ";
        cout<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-->0) solve();
    return 0;
}