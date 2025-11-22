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
int n,m,k; 
vector<vector<pii>> adj;
vi special;
using T = tuple<int,int,int>;
vector<T> edges;

struct DSU{
    vi par;
    DSU(int n){
        par.resize(n);
        iota(all(par),0);
    }
    int find(int x){
        return x==par[x]?x:par[x]=find(par[x]);
    }
    void merge(int u,int v){
        par[find(u)] = find(v);
    };
};

// Main Function
void solve() {
    cin>>n>>m>>k;
    adj.assign(n,{});
    special.resize(k);
    edges.clear();
    DSU dsu(n); 
    for(auto& it: special){
        cin>>it; --it;
    }
    fr(i,m){
        int u,v,w; cin>>u>>v>>w;
        --u; --v;
        edges.pb(make_tuple(w,u,v));
    }
    sort(all(edges));
    for(auto& [w,u,v]: edges){
        if(dsu.find(u)==dsu.find(v)) continue;
        adj[u].pb(mp(v,w));
        adj[v].pb(mp(u,w));
        dsu.merge(u,v);
    };
    auto dfs = [&](int s){
        vi dist(n,-1);
        dist[s] =0;
        stack<int> st;
        st.push(s);
        while(!st.empty()){
            auto node = st.top(); st.pop();
            for(auto& [v,w]: adj[node]){
                if(dist[v]==-1){
                    dist[v] = max(dist[node],w);
                    st.push(v);
                }
            }
        }
        return dist;
    };
    int s = special[0];
    vi dists = dfs(s);
    int A = s,best = -1;
    for(auto& it: special){
        if(dists[it]>best){
            best = dists[it];
            A = it;
        }
    }
    vi distA = dfs(A);
    int B = A;best=-1;
    for(auto& it: special){
        if(distA[it]>best){
            best = distA[it];
            B = it;
        }
    }
    vi distB = dfs(B);
    for(auto& it: special){
        cout<<max(distA[it],distB[it])<<" ";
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