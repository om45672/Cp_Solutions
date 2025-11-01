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
#define rep(i,A,b) for(int i=(A);i<=(b);++i)
#define per(i,A,b) for(int i=(A);i>=(b);--i)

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
ll power(ll A, ll b, ll m = MOD) {
    ll res = 1;
    while (b) {
        if (b & 1) res = res * A % m;
        A = A * A % m;
        b >>= 1;
    }
    return res;
}

// GCD
ll gcd(ll A, ll b) { return b ? gcd(b, A % b) : A; }

// LCM
ll lcm(ll A, ll b) { return (A / gcd(A, b)) * b; }

// Inverse Modulo
ll mod_inv(ll A, ll m = MOD) { return power(A, m - 2, m); }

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

// Main Function
void solve() {
    int r,c;
    cin>>r>>c;
    vector<string> cross(r);
    for(auto& it : cross) cin>>it;
    int n; cin>>n;
    vector<vector<vi>> all_cnt;
    auto empty = [&](vi& arr){
        for(auto& it: arr) if(it) return false;
        return true;
    };
    while(n--){
        string s; cin>>s;
        vector<int> hash(26,0);
        for(auto& it: s) hash[it-'A']++;
        int len = s.size();
        vector<vector<int>> vis(r,vector<int>(c,0));
        fr(i,r) fr(j,c){
            // right
            auto temp = hash;
            bool ok = true;
            for(int k=0;k<len && (j+k)<c;++k){
                int idx = cross[i][j+k]-'A';
                if(temp[idx]==0){ ok = false; break; }
                temp[idx]--;
            }
            if(ok && empty(temp)) for(int k=0;k<len && (j+k)<c;++k) vis[i][j+k] = 1;

            // down
            temp = hash;
            ok = true;
            for(int k=0;k<len && (i+k)<r;++k){
                int idx = cross[i+k][j]-'A';
                if(temp[idx]==0){ ok = false; break; }
                temp[idx]--;
            }
            if(ok && empty(temp)) for(int k=0;k<len && (i+k)<r;++k) vis[i+k][j] = 1;

            // right-down diagonal
            temp = hash;
            ok = true;
            for(int k=0;k<len && (i+k)<r && (j+k)<c;++k){
                int idx = cross[i+k][j+k]-'A';
                if(temp[idx]==0){ ok = false; break; }
                temp[idx]--;
            }
            if(ok && empty(temp)) for(int k=0;k<len && (i+k)<r && (j+k)<c;++k) vis[i+k][j+k] = 1;

            // left-down diagonal
            temp = hash;
            ok = true;
            for(int k=0;k<len && (i+k)<r && (j-k)>=0;++k){
                int idx = cross[i+k][j-k]-'A';
                if(temp[idx]==0){ ok = false; break; }
                temp[idx]--;
            }
            if(ok && empty(temp)) for(int k=0;k<len && (i+k)<r && (j-k)>=0;++k) vis[i+k][j-k] = 1;
        }
        all_cnt.pb(vis);
    }
    vector<vi> res(r,vi(c,0));
    for(int i=0;i<sz(all_cnt);++i){
        for(int j=i+1;j<sz(all_cnt);++j){
            fr(a,r) fr(b,c){
                if(all_cnt[i][a][b] and all_cnt[j][a][b]) res[a][b] = 1;
            }
        }
    }
    int ret = 0;
    for(auto& it: res) for(auto& i: it) ret+=i;
    cout<<ret<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-->0) solve();
    return 0;
}
