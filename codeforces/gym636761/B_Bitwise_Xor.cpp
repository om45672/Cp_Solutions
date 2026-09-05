#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = int;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
#define vf views::filter
const int MOD = 1e9 + 7;
const int mod = 998244353;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << '\n'; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

struct mint {
    int x;

    mint(){ x = 0; }
    mint(int32_t xx){
        x = xx % mod;
        if(x < 0) x += mod;
    }

    mint(int xx){
        x = xx % mod;
        if(x < 0) x += mod;
    }

    int val() const{
        return x;
    }

    mint& operator+=(const mint &b){
        x += b.x;
        if(x >= mod) x -= mod;
        return *this;
    }

    mint& operator-=(const mint &b){
        x -= b.x;
        if(x < 0) x += mod;
        return *this;
    }

    mint& operator*=(const mint &b){
        x = (x * b.x) % mod;
        return *this;
    }

    mint& operator/=(const mint &b){
        *this = *this * b.inv();
        return *this;
    }

    mint power(int n) const{
        mint a = *this;
        mint r = 1;

        while(n){
            if(n & 1) r *= a;
            a *= a;
            n >>= 1;
        }

        return r;
    }

    mint inv() const{
        return power(mod - 2);
    }

    friend mint operator+(mint a, const mint &b){
        return a += b;
    }

    friend mint operator-(mint a, const mint &b){
        return a -= b;
    }

    friend mint operator*(mint a, const mint &b){
        return a *= b;
    }

    friend mint operator/(mint a, const mint &b){
        return a /= b;
    }

    friend ostream& operator<<(ostream& os, const mint &m){
        return os << m.x;
    }
};

int x;
int H;
int XLOW;

const int MAXI = 18000005; 
int32_t trie[MAXI][2];
int32_t cnt[MAXI];
int32_t node_cnt = 0;

void init_trie() {
    trie[0][0] = trie[0][1] = 0;
    cnt[0] = 0;
    node_cnt = 0;
}

void add(int num) {
    int curr = 0;
    cnt[curr]++;

    for(int i = H - 1; i >= 0; --i){
        int bit = (num >> i) & 1LL;

        if(!trie[curr][bit]) {
            trie[curr][bit] = ++node_cnt;
            trie[node_cnt][0] = trie[node_cnt][1] = 0;
            cnt[node_cnt] = 0;
        }

        curr = trie[curr][bit];
        cnt[curr]++;
    }
}

int dfs(int idx, int num, int curr) {
    if(idx < 0) return cnt[curr];

    int xb = (XLOW >> idx) & 1LL;
    int nb = (num >> idx) & 1LL;

    if(xb == 0) {
        int ans = 0;
        if(trie[curr][nb ^ 1]) ans += cnt[trie[curr][nb ^ 1]];
        if(trie[curr][nb]) ans += dfs(idx - 1, num, trie[curr][nb]);
        return ans;
    }
    
    if(trie[curr][nb ^ 1]) return dfs(idx - 1, num, trie[curr][nb ^ 1]);

    return 0;
}

int get(int num) {
    return dfs(H - 1, num, 0);
}

void solve() {
    int n;
    cin >> n >> x;

    vi a(n);
    fr(i, n) cin >> a[i];

    if(x == 0) {
        cout << (mint(2).power(n) - 1) << '\n';
        return;
    }

    H = 63 - __builtin_clzll(x);
    XLOW = x ^ (1LL << H);

    map<int, array<vector<int>, 2>> groups;
    for(int v : a) {
        int high = v >> (H + 1);
        int bit = (v >> H) & 1LL;
        groups[high][bit].push_back(v);
    }

    mint ans = 1;

    for(auto &[high, sides] : groups) {
        auto &zero = sides[0];
        auto &one  = sides[1];

        mint cross = 0;

        if(!zero.empty() && !one.empty()) {
            init_trie();

            for(int v : one)
                add(v);

            for(int v : zero)
                cross += get(v);
        }

        mint ways = mint(1) + (int)zero.size() + (int)one.size() + cross;
        ans *= ways;
    }

    ans -= 1;
    cout << ans << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while(_--) solve();
    return 0;
}