#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
// #include<atcoder/modint>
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
const int mod = 998244353;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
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
// usint mint = atcoder::modint998244353;
int get(int lim,int d){
    vi primes;
    int x = d;
    for (int i = 2; i * i <= x;++i){
        if(x%i==0){
            primes.pb(i);
            while(x%i==0)
                x /= i;
        }
    }
    if(x>1)
        primes.pb(x);
    int k = sz(primes);
    int bad = 0;
    for (int mask = 1; mask < (1 << k);++mask){
        int mul = 1, bits = 0;
        for (int j = 0; j < k;++j){
            if((mask>>j)&1){
                mul *= primes[j];
                bits++;
            }
        }
        int cnt = lim / mul;
        if(bits%2==0)
            cnt = -cnt;
        bad += cnt;
    }
    return lim - bad;
}
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    vi a(n);
    fr(i, n) cin >> a[i];
    rep(i,1,n-1){
        if(a[i-1]%a[i]!=0){
            cout << 0 << endl;
            return;
        }
    }
    int ans = 1;
    rep(i,1,n-1){
        int d = a[i - 1] / a[i];
        int lim = m / a[i];
        ans = ans * get(lim, d) % mod;
    }
    cout << ans << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}