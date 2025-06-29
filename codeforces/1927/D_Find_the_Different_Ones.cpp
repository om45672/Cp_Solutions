#include <bits/stdc++.h>
using namespace std;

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
class SegmentTree {
    int n;
    vector<int> arr;
    vector<int> minTree, maxTree;

    void build(int node, int start, int end) {
        if (start == end) {
            minTree[node] = start;
            maxTree[node] = start;
        } else {
            int mid = (start + end) / 2;
            build(2 * node, start, mid);
            build(2 * node + 1, mid + 1, end);
            int leftMin = minTree[2 * node];
            int rightMin = minTree[2 * node + 1];
            minTree[node] = (arr[leftMin] <= arr[rightMin]) ? leftMin : rightMin;

            int leftMax = maxTree[2 * node];
            int rightMax = maxTree[2 * node + 1];
            maxTree[node] = (arr[leftMax] >= arr[rightMax]) ? leftMax : rightMax;
        }
    }

    int queryMin(int node, int start, int end, int l, int r) {
        if (r < start || end < l)
            return -1;
        if (l <= start && end <= r)
            return minTree[node];

        int mid = (start + end) / 2;
        int left = queryMin(2 * node, start, mid, l, r);
        int right = queryMin(2 * node + 1, mid + 1, end, l, r);

        if (left == -1) return right;
        if (right == -1) return left;
        return (arr[left] <= arr[right]) ? left : right;
    }

    int queryMax(int node, int start, int end, int l, int r) {
        if (r < start || end < l)
            return -1;
        if (l <= start && end <= r)
            return maxTree[node];

        int mid = (start + end) / 2;
        int left = queryMax(2 * node, start, mid, l, r);
        int right = queryMax(2 * node + 1, mid + 1, end, l, r);

        if (left == -1) return right;
        if (right == -1) return left;
        return (arr[left] >= arr[right]) ? left : right;
    }

public:
    SegmentTree(const vector<int>& input) {
        arr = input;
        n = arr.size();
        minTree.resize(4 * n);
        maxTree.resize(4 * n);
        build(1, 0, n - 1);
    }

    int getMinIndex(int l, int r) {
        return queryMin(1, 0, n - 1, l, r);
    }

    int getMaxIndex(int l, int r) {
        return queryMax(1, 0, n - 1, l, r);
    }
};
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
    int n; cin>>n;
    vi a(n);
    for(auto& it: a){
        cin>>it;
    }
    SegmentTree st(a);
    int q; cin>>q;
    while(q--){
        int l,r; cin>>l>>r;
        l--; r--;
        int mini = st.getMinIndex(l,r);
        int maxi = st.getMaxIndex(l,r);
        if(a[mini]!=a[maxi]){
            cout<<mini+1<<" "<<maxi+1<<endl;
        }
        else{
            cout<<-1<<" "<<-1<<endl;
        }
    }
    cout<<endl;
}

signed main() {
    OmPatel();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}