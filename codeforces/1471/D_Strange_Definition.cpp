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

// Global
const int N = 1e6 + 5;
int sieve[N];
void pre(){
    fr(i,N) sieve[i] = i;
    for (int i = 2; i < N;++i){
        if(sieve[i]==i){
            for (int j = i * i; j < N;j+=i){
                if(sieve[j]==j){
                    sieve[j] = i;
                }
            }
        }
    }
}

int comp(int x){
    int res = 1;
    while(x>1){
        int p = sieve[x], cnt = 0;
        while(x%p==0){
            x /= p;
            cnt++;
        }
        if(cnt&1)
            res *= p;
    }
    return res;
}
int n, q;
vi a;
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    fr(i, n) cin >> a[i];

    map<int, vi> mpp;
    int perf = 0;

    fr(i,n){
        int req = comp(a[i]);
        if(req==1) perf++;
        else mpp[req].pb(i);
    }

    int zero = perf;
    int onesec = perf;
    int oddmx = 0; 

    for(auto& [_, vec] : mpp){
        zero = max(zero, sz(vec));
        if(sz(vec) % 2 == 0) onesec += sz(vec);
        else oddmx = max(oddmx, sz(vec));
    }

    cin >> q;
    while(q--){
        int w;
        cin >> w;
        if(w==0) cout << zero << '\n';
        else cout << max(onesec, oddmx) << '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    pre();
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}