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

// Sorting
template <typename T> void sort_asc(vector<T> &v) { sort(all(v)); }
template <typename T> void sort_desc(vector<T> &v) { sort(rall(v)); }

// Main Function
void solve() {
  int n,q;
  cin>>n>>q;
  vll a(n);
  ll sum =0;
  for(auto& it: a){
    cin>>it;
    sum+=it;
  }
  unordered_map<int,int>mp1;
  map<pair<int,int>,int>mp2;

  int flag = 0;
  int cv=0;
  int ct=0;
  for(int i=0;i<n;i++) mp1[i]=a[i];
  while(q--){
    int type;
    cin>>type;
    
    if(type == 1){
        int i,x;
        
        cin>>i>>x;
        i--;
        if(flag == 0){
            sum+=x;
            sum-=mp1[i];
            mp1[i]=x;
            cout<<sum<<endl;
            mp2[{ct,i}]++;
          
        }
        else{
            if(mp2.find({ct,i})==mp2.end()){
                sum-=cv;
                sum+=x;
                mp1[i]=x;
                mp2[{ct,i}]++;
                cout<<sum<<endl;
            }
            else{
                sum-=mp1[i];
                sum+=x;
                mp1[i]=x;
                cout<<sum<<endl;
            }
        }

    }
    else{
        int x;
        cin>>x;
        flag = 1;
        sum = x*n;  
        cv=x;   
        ct++;
        cout<<sum<<endl;                             
    }
  }


  
}

signed main() {
    OmPatel();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}