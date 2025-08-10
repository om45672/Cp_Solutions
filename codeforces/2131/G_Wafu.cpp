#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

// Aliases
using ll = int;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;

// Constants
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;

int fact[65];
void pre(){
    fact[0] = 1;
    fact[1] = 1;
    for(int i=2;i<65;++i){
        fact[i] = fact[i-1]*i%MOD;
    }
}

void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

ll power(ll a, ll b, ll m = MOD) {
    ll res = 1;
    a %= m;
    while (b) {
        if (b & 1) res = res * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return res;
}
int add(int N) {
    if (N <= 0) return 1;
    int res = 1;
    for (int j = 1; (1LL << (j-1)) <= N; ++j) {
        int cnt = (N >> (j-1)) - (N >> j);
        if (cnt > 0) {
            res = (int)res * power(j % MOD, cnt) % MOD;
        }
    }
    return res;
}
int pre(int s, int t) {
    if (t == 0) return 1;
    int res = 1;
    res = (int)res * (s % MOD) % MOD;
    if (t == 1) return res;
    int N = t - 1;
    int p = add(N);
    res = (int)res * p % MOD;
    return res;
}

void solve() {
    int n; int k; cin>>n>>k;
    vi a(n);
    int score = 1;
    for(auto& it: a) cin>>it;
    sort(a.begin(), a.end());
    int remaining = k;
    for(int idx=0; idx<n && remaining>0; ++idx){
        int val = a[idx];
        int exp = val - 1;
        int maxlen;
        if (exp >= 60) {
            maxlen = remaining;
        } else if (exp < 0) {
            maxlen = 1;
        } else {
            maxlen = (1LL << exp);
            if (maxlen > remaining) maxlen = remaining;
        }
        int take = min(maxlen, remaining);
        int contrib = pre(val, take);
        score = (int)score * contrib % MOD;
        remaining -= take;
    }
    cout<< (score % MOD + MOD) % MOD <<endl;
}

signed main() {
    pre();
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}
