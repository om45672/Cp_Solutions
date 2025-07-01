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

bool poss(int x, vector<pll>& se){
    for(auto& [s,e]: se){
        if(x<s) return 0;
        else x = e + (x - s);
    }
    return 1;
}

// Main Function
void solve() {
    int n; cin >> n;
    vector<vi> a(n);
    vector<pll> se;
    for(int i = 0; i < n; ++i){
        int k; cin >> k;
        int need = -INF;
        for(int j = 0; j < k; ++j){
            int z; cin >> z;
            a[i].pb(z);
            need = max(need, z - j);
        }
        int st = need + 1;
        int end = st + k;
        se.eb(st, end);
    }
    sort(all(se));
    int low = 1, high = (ll)1e18;
    int ans = high;
    while(low <= high){
        int mid  = (low + high) >> 1;
        if(poss(mid, se)){
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    cout << ans << endl;
}

signed main() {
    OmPatel();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
