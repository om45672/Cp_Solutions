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
pair<vector<int>, vector<int>> get(vector<vector<int>> &g) {
    int n = (int)g.size();
    vector<vector<int>> gr(n);
    for (int u = 0; u < n; ++u) {
        for (int v : g[u]) gr[v].push_back(u);
    }
    vector<int> order;
    vector<char> vis(n, 0);
    function<void(int)> dfs1 = [&](int u) {
        vis[u] = 1;
        for (int v : g[u]) if (!vis[v]) dfs1(v);
        order.push_back(u);
    };
    for (int i = 0; i < n; ++i) if (!vis[i]) dfs1(i);

    // second pass
    vector<int> comp(n, -1);
    int sccCnt = 0;
    function<void(int)> dfs2 = [&](int u) {
        comp[u] = sccCnt;
        for (int v : gr[u]) if (comp[v] == -1) dfs2(v);
    };
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        if (comp[u] == -1) {
            dfs2(u);
            sccCnt++;
        }
    }

    if (sccCnt == 1) return {{}, {}};

    vector<int> indeg(sccCnt, 0), outdeg(sccCnt, 0);
    for (int u = 0; u < n; ++u) {
        for (int v : g[u]) {
            if (comp[u] != comp[v]) {
                outdeg[comp[u]]++;
                indeg[comp[v]]++;
            }
        }
    }

    vector<int> sources, sinks;
    for (int i = 0; i < sccCnt; ++i) {
        if (indeg[i] == 0) sources.push_back(i);
        if (outdeg[i] == 0) sinks.push_back(i);
    }
    vector<int> rep(sccCnt, -1);
    for (int i = 0; i < n; ++i) if (rep[comp[i]] == -1) rep[comp[i]] = i;

    int k = max((int)sources.size(), (int)sinks.size());
    vector<int> from, to;
    for (int i = 0; i < k; ++i) {
        int u = rep[sinks[i % sinks.size()]];
        int v = rep[sources[(i + 1) % sources.size()]];
        from.push_back(u);
        to.push_back(v);
    }

    return {from, to};
}


// Main Function
void solve() {
    int n; cin>>n;
    vector<vi> adj(n);
    for(int i=0;i<n;++i){
        int v; cin>>v;
        --v;
        adj[i].pb(v);
    }
    auto [from,to] = get(adj);
    cout<<sz(from)<<endl;
    for(int i=0;i<sz(from);++i){
        cout<<from[i]+1<<" "<<to[i]+1<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-->0) solve();
    return 0;
}