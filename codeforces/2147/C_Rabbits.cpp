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
vector<pii> countOnesAroundZeros(const string &s) {
    int n = s.size();
    vector<int> onesPrefix(n+1, 0);

    for (int i = 0; i < n; ++i) {
        onesPrefix[i+1] = onesPrefix[i] + (s[i] == '1');
    }

    vector<int> zeroPos;
    for (int i = 0; i < n; ++i)
        if (s[i] == '0') zeroPos.push_back(i);

    vector<pii> result;
    int m = zeroPos.size();
    for (int i = 0; i < m; ++i) {
        int prevZero = (i == 0 ? -1 : zeroPos[i-1]);
        int nextZero = (i == m-1 ? n : zeroPos[i+1]);

        int countBefore = onesPrefix[zeroPos[i]] - onesPrefix[prevZero+1];
        int countAfter = onesPrefix[nextZero] - onesPrefix[zeroPos[i]+1];

        result.push_back({countBefore, countAfter});
    }

    return result;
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
class DisjointSet {
    vector<int> rank, parent, size, xorToPar;
public:
    DisjointSet(int n) {
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        size.resize(n + 1, 1);
        xorToPar.resize(n + 1, 0);
        for (int i = 0; i <= n; i++) parent[i] = i;
    }
    pair<int,int> find(int node) {
        if (node == parent[node]) return {node, 0};
        auto pr = find(parent[node]);
        parent[node] = pr.first;
        xorToPar[node] ^= pr.second;
        return {parent[node], xorToPar[node]};
    }
    int findUPar(int node) {
        if (node == parent[node]) return node;
        return parent[node] = findUPar(parent[node]);
    }
    bool unite(int u, int v, int val) {
        auto pu = find(u);
        auto pv = find(v);
        int ru = pu.first, rv = pv.first;
        int xu = pu.second, xv = pv.second;
        if (ru == rv) {
            return ((xu ^ xv) == val);
        }
        if (rank[ru] < rank[rv]) {
            parent[ru] = rv;
            xorToPar[ru] = xu ^ xv ^ val;
        } else if (rank[rv] < rank[ru]) {
            parent[rv] = ru;
            xorToPar[rv] = xu ^ xv ^ val;
        } else {
            parent[rv] = ru;
            xorToPar[rv] = xu ^ xv ^ val;
            rank[ru]++;
        }
        return true;
    }
    void unionByRank(int u, int v) {
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if (ulp_u == ulp_v) return;
        if (rank[ulp_u] < rank[ulp_v]) {
            parent[ulp_u] = ulp_v;
        }
        else if (rank[ulp_v] < rank[ulp_u]) {
            parent[ulp_v] = ulp_u;
        }
        else {
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }

    void unionBySize(int u, int v) {
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if (ulp_u == ulp_v) return;
        if (size[ulp_u] < size[ulp_v]) {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};


// Main Function
void solve() {
    int n; cin >> n;
    string temp; cin >> temp;
    string s = " " + temp;
    vi pos(n+1,-1);
    int sz = 0;
    for(int i=1;i<=n;++i) if(s[i]=='0') pos[i] = ++sz;

    DisjointSet dsu(sz+1);
    bool ok = 1;
    vi brute(sz+1,-1);

    auto chk = [&](int node,int val){
        auto par = dsu.find(node);
        int vval = val^par.second;
        if(brute[par.first]==-1) brute[par.first] = vval;
        else if(brute[par.first]!=vval) return false;
        return true;
    };

    for(int i=1;i<=n && ok;++i){
        if(s[i]=='0') continue;

        bool l = (i-1>=1 && s[i-1]=='0');
        bool r = (i+1<=n && s[i+1]=='0');

        if(l && r){
            if(!dsu.unite(pos[i-1],pos[i+1],1)) ok = 0;
        }
        else if(l){
            if(!chk(pos[i-1],1)) ok = 0;
        }
        else if(r){
            if(!chk(pos[i+1],0)) ok = 0;
        }
    }
    ok ? yes : no;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-->0) solve();
    return 0;
}