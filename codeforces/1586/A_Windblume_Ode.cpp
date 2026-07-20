#include<bits/stdc++.h>
using namespace std;

#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template<class T> using oset = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// oset<int> s; -> s.find_by_order(k), s.order_of_key(k)

#pragma GCC optimize("O3,unroll-loops,no-stack-protector")

#define int long long
#define all(x) x.begin(),x.end()
#define rall(x) x.rbegin(),x.rend()
#define sz(x) (int)(x.size())
#define uniq(v) v.erase(unique(all(v)), v.end())
#define ln '\n'
#define sp ' '
#define ff first
#define ss second
#define mem1(a) memset(a,-1,sizeof(a))
#define mem0(a) memset(a,0,sizeof(a))
#define yes cout<<"YES"<<ln
#define no cout<<"NO"<<ln
#define pb push_back
#define ppb pop_back
#define popcount(n) __builtin_popcountll(n)
#define MSB(n) (63 - __builtin_clzll(n))
#define LSB(n) __builtin_ctzll(n)
#define Mickeyy() ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL)

using pii = pair<int, int>;
using vi = vector<int>;
using vs = vector<string>;
using vb = vector<bool>;
using vvi = vector<vi>;
using vii = vector<pii>;
using vvii = vector<vii>;
template<int N> using va = vector<array<int, N>>;
template<typename T> using pq = priority_queue<T>;
template<typename T> using pqg = priority_queue<T, vector<T>, greater<T>>;

// FORWARD
#define rep2(i, e) for(int i = 0; i <= (int)(e); ++i)
#define rep3(i, s, e) for(int i = (s); i <= (int)(e); ++i)
#define GET_MACRO(_1, _2, _3, NAME, ...) NAME
#define EXPAND(x) x
#define rep(...) EXPAND(GET_MACRO(__VA_ARGS__, rep3, rep2)(__VA_ARGS__))

// REVERSE
#define rev2(i, e) for(int i = (int)(e); i >= 0; --i)
#define rev3(i, s, e) for(int i = (s); i >= (int)(e); --i)
#define GET_MACRO_REV(_1, _2, _3, NAME, ...) NAME
#define EXPAND_REV(x) x
#define rev(...) EXPAND_REV(GET_MACRO_REV(__VA_ARGS__, rev3, rev2)(__VA_ARGS__))

// I/O
template<typename T, size_t N> istream& operator>>(istream& in, array<T, N>& a) { for(auto &x : a) in >> x; return in; }
template<typename T, size_t N> ostream& operator<<(ostream& out, const array<T, N>& a) { for(auto &x : a) out << x << " "; return out; }
template<typename T1, typename T2> istream& operator>>(istream& in, pair<T1, T2>& p) { return in >> p.first >> p.second; }
template<typename T1, typename T2> ostream& operator<<(ostream& out, const pair<T1, T2>& p) { return out << "(" << p.first << ", " << p.second << ")"; }
template<typename T> istream& operator>>(istream& in, vector<T>& v) { for (auto& x : v) in >> x; return in; }
template<typename T> ostream& operator<<(ostream& out, const vector<T>& v) { for (const auto& x : v) out << x << " "; return out; }
template<typename T> istream& operator>>(istream& in, vector<vector<T>>& v) { for (auto& row : v) in >> row; return in; }
template<typename T> ostream& operator<<(ostream& out, const vector<vector<T>>& v) { for (const auto& row : v) out << row << '\n'; return out; }

// RANDOM
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
int getRand(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

// TIMER
#ifndef ONLINE_JUDGE
struct Timer {
    clock_t start;
    Timer() { start = clock(); }
    ~Timer() {
        double duration = (double)(clock() - start) / CLOCKS_PER_SEC;
        cerr<<fixed<<setprecision(9);
        cerr<<"\n\e[94m"<<"Execution Time: "<<duration<<"s"<<"\e[39m"<<ln;
    }
};
Timer _timer; 
#endif

// TESTCASE SEPARATOR
#ifndef ONLINE_JUDGE
    int tc_cnt = 1;
    #define TC_SEP() cerr << "\e[32m--- Case # " << tc_cnt++ << " ---\e[0m" << ln;
#else
    #define TC_SEP()
#endif

// DEBUG UTILITIES
#ifndef ONLINE_JUDGE
    #define dbg(x...) do { cerr << "\e[96m" << #x << " = "; _print(x); cerr << "\e[39m" << ln; } while (0)
#else
    #define dbg(x...)
#endif

void _print(int32_t t) {cerr << t;}
void _print(int64_t t) {cerr << t;}
void _print(string t) {cerr << '"' << t << '"';}
void _print(const char *t) {cerr << '"' << t << '"';}
void _print(char t) {cerr << '\'' << t << '\'';}
void _print(double t) {cerr << t;}
void _print(long double t) {cerr << t;}
void _print(unsigned long long t) {cerr << t;}
void _print(bool t) {cerr << (t ? 1 : 0);}

template<class T, class V> void _print(pair<T, V> p);
template<class T> void _print(T v);
template<class T> void _print(vector<vector<T>> v);
template<class T, size_t N> void _print(const array<T, N>& v);
template<size_t N> void _print(bitset<N> v);
template<class T, size_t... Is> void print_tuple(const T& t, index_sequence<Is...>);
template<class... T> void _print(const tuple<T...>& t);
template<class T> void _print(stack<T> s);
template<class T> void _print(queue<T> q);
template<class T> void _print(priority_queue<T> pq);
template<class T, class Container, class Compare> void _print(priority_queue<T, Container, Compare> pq);

template<typename T, typename... V> void _print(T t, V... v) { _print(t); if constexpr (sizeof...(v) > 0) { cerr << ", "; _print(v...); } }
template<class T, class V> void _print(pair<T, V> p) { cerr << "{"; _print(p.first); cerr << ", "; _print(p.second); cerr << "}"; }
template<class T> void _print(T v) { cerr << "[ "; for(auto i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<class T> void _print(vector<vector<T>> v) { cerr << "[\n"; for(auto i : v) { cerr << "  "; _print(i); cerr << "\n"; } cerr << "]"; }
template<class T, size_t N> void _print(const array<T, N>& v) { cerr << "{"; for(size_t i=0; i<N; ++i) { if(i) cerr << ", "; _print(v[i]); } cerr << "}"; }
template<size_t N> void _print(bitset<N> v) { cerr << v; }
template<class T, size_t... Is> void print_tuple(const T& t, index_sequence<Is...>) { cerr << "("; (..., (cerr << (Is == 0 ? "" : ", ") << get<Is>(t))); cerr << ")"; }
template<class... T> void _print(const tuple<T...>& t) { print_tuple(t, make_index_sequence<sizeof...(T)>()); }
template<class T> void _print(stack<T> s) { cerr << "[ "; while (!s.empty()) { _print(s.top()); s.pop(); cerr << " "; } cerr << "]"; }
template<class T> void _print(queue<T> q) { cerr << "[ "; while (!q.empty()) { _print(q.front()); q.pop(); cerr << " "; } cerr << "]"; }
template<class T> void _print(priority_queue<T> pq) { cerr << "[ "; while (!pq.empty()) { _print(pq.top()); pq.pop(); cerr << " "; } cerr << "]"; }
template<class T, class Container, class Compare> void _print(priority_queue<T, Container, Compare> pq) { cerr << "[ "; while (!pq.empty()) { _print(pq.top()); pq.pop(); cerr << " "; } cerr << "]"; }

// CONSTANTS
const int mod = 1e9 + 7;
const long long INF = 1e18;
const int dx[] = {1, -1, 0, 0};
const int dy[] = {0, 0, 1, -1};

// MATHS
int add(int a, int b, int m = mod) { return ((a % m) + (b % m)) % m; }
int sub(int a, int b, int m = mod) { return ((a % m) - (b % m) + m) % m; }
int mul(int a, int b, int m = mod) { return ((a % m) * (b % m)) % m; }
int power(int a, int b, int m = mod) { int res = 1; a %= m; while (b > 0) { if (b & 1) res = mul(res, a, m); a = mul(a, a, m); b >>= 1; } return res; }
int mod_inv(int n, int m = mod) { return power(n, m - 2, m); }
int Mid(int l, int r) { return l + (r - l) / 2; }
int gcd(int a, int b) { while (b) { a %= b; swap(a, b); } return a; }
int lcm(int a, int b) { return (a / gcd(a, b)) * b; }

// can i prove sirf 1 hatane se kaam ho jayega?


const int MAX_N = 1e7 + 5;
vector<bool> isPrime(MAX_N, true);
vector<int> primes;

void precomputeSieve() {
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; 1LL * i * i < MAX_N; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j < MAX_N; j += i)
                isPrime[j] = false;
        }
    }
    for (int i = 2; i < MAX_N; i++) {
        if (isPrime[i]) primes.push_back(i);
    }
}


void solve(){
    int n;
    cin>>n;
    vi v(n);
    cin>>v;


    int sum = accumulate(all(v), 0ll);


    dbg(sum);

    if(!isPrime[sum]){
        cout<<n<<ln;
        rep(i,1,n) cout<<i<<sp;
        cout<<ln;
        return;
    }

    rep(i,n-1){
        if(!isPrime[sum - v[i]]){
            cout<<n-1<<ln;
            rep(_,1,n){
                if(i + 1 == _) continue;
                cout<<_<<sp;
            }
            cout<<ln;
            return;
        }
    }


    // but kya yeh hamesha chalega?
    // it think so 







}

signed main(){
    precomputeSieve();
    Mickeyy();
    int t = 1;
    cin>>t;
    while(t--){
        solve();
    }
    return 0;
}