#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
const int MOD = 1e9 + 7;
const int mod = 1e9+9;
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

// Global
// ERRICHTO'S solution
const int N = 3e5 + 5;
const int pot = 1024 * 512;
int f[N], in[N], s_in[N];
pii lazy[2 * pot+5];
int seg[2 * pot+5];
int F(int i){
    if(i>=0)
        return f[i];
    i = -i;
    if(i%2==0)
        return (mod - f[i])%mod;
    return f[i];
}
int FN(int f0,int f1,int n){
    int a = f[n + 1];
    a *= f0;
    a %= mod;
    int b = f[n + 2] - 1 + mod;
    b *= f1;
    b %= mod;
    return (a + b) % mod;
}

void update(int a,int b,int x){
    for (int i = x + pot;i;i /= 2){
        lazy[i] = {(lazy[i].ff + a) % mod, (lazy[i].ss + b) % mod};
        seg[i] = (seg[i] + FN(a, b, x)) % mod;
    }
}

int query(int x){
    int res = 0;
    for (int i = x + pot; i;i/=2)
        if(i%2==0)
            res = (res + FN(lazy[i + 1].ff, lazy[i + 1].ss, x)) % mod;
    for (int i = x + 1 + pot; i;i/=2)
        if(i&1)
            res = (res + seg[i - 1]) % mod;
    return (res + s_in[x]) % mod;
}

// Main Function
void solve() {
    int n, q;
    cin >> n >> q;
    rep(i,1,n) cin >> in[i];
    rep(i, 1, n) s_in[i] = (s_in[i - 1] + in[i]) % mod;
    while(q--){
        int t, l, r;
        cin >> t >> l >> r;
        if(t&1){
            int a = F(1 - l), b = F(2 - l);
            update(mod - a, mod - b, l - 1);
            update(a, b, r);
        } else{
            cout << (query(r) - query(l - 1) + mod) % mod << endl;
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    f[1] = 1;
    for (int i = 2; i < N;++i)
        f[i] = (f[i - 1] + f[i - 2]) % mod;
        while (_-- > 0)
            solve();
    return 0;
}