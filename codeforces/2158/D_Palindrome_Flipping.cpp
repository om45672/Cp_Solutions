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
using T = tuple<int,int,int>;
#define mt make_tuple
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
vector<vector<T>> mini;

void pre(){
    rep(len,4,7){
        int maxlen = 1<<len;
        mini[len].resize(maxlen, mt(-1,0,0));
        vi steps(maxlen,-1);
        queue<int> q;
        steps[0] = 0;
        q.push(0);
        while(!q.empty()){
            int node = q.front(); q.pop();
            fr(i,len) rep(j,i+1,len-1){
                bool found = true;
                for(int k=0; 2*k < j-i; ++k){
                    if(((node>>(i+k))&1) != ((node>>(j-k))&1)){
                        found = false;
                        break;
                    }
                }
                if(!found) continue;
                int mask = ((1<<(j-i+1))-1)<<i;
                int nxt = node ^ mask;
                if(steps[nxt] == -1){
                    steps[nxt] = steps[node] + 1;
                    mini[len][nxt] = mt(node,i,j);
                    q.push(nxt);
                }
            }
        }
    }
}
// Main Function
void solve() {
    int n; cin >> n;
    string s,t; cin >> s >> t;
    vector<pii> ans;
    string temp = s;
    int curr = 0;
    int m = n;
    while(m > 0){
        int rm = 4 + (m % 4);
        m -= rm;
        int mask = 0;
        fr(i,rm) if(temp[curr+i] == '1') mask |= (1<<i);
        while(mask){
            auto [par,i,j] = mini[rm][mask];
            ans.pb(mp(curr+i+1, curr+j+1));
            rep(k, curr+i, curr+j){
                temp[k] = (temp[k]=='0'?'1':'0');
            }
            mask = par;
        }
        curr += rm;
    }
    curr = 0;
    m = n;
    while(m > 0){
        int rm = 4 + (m % 4);
        m -= rm;
        int mask = 0;
        fr(i,rm) if(t[curr+i] == '1') mask |= (1<<i);
        vector<pii> rev;
        while(mask){
            auto [par,i,j] = mini[rm][mask];
            rev.pb(mp(i,j));
            mask = par;
        }
        per(idx, sz(rev)-1, 0){
            auto [i,j] = rev[idx];
            ans.pb(mp(curr+i+1, curr+j+1));

            rep(l, curr+i, curr+j){
                temp[l] = (temp[l]=='0'?'1':'0');
            }
        }
        curr += rm;
    }

    if(sz(ans) > 2*n){
        cout << -1 << endl;
        return;
    }

    cout<<sz(ans)<<endl;
    for(auto &[i,j] : ans) cout<<i<<" " <<j<<endl;
}


signed main() {
    OmPatel();
    mini.assign(10,{});
    pre();
    int _ = 1;
    cin >> _;
    while (_-->0) solve();
    return 0;
}