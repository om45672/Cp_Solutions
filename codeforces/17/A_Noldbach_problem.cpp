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

// Main Function
void solve() {
    int n, k; 
    cin >> n >> k;

    vector<int> isprime(n+1, 1);
    isprime[0] = isprime[1] = 0;
    for(int i = 2; i * i <= n; ++i)
        if(isprime[i])
            for(int j = i * i; j <= n; j += i)
                isprime[j] = 0;

    vector<int> primes;
    for(int i = 2; i <= n; ++i)
        if(isprime[i]) primes.pb(i);

    int cnt = 0;
    for(int i = 0; i + 1 < sz(primes); ++i){
        int x = primes[i] + primes[i+1] + 1;
        if(x <= n && isprime[x])
            cnt++;
    }

    (cnt >= k) ? yes : no;
}


signed main() {
    OmPatel();
    solve();
    return 0;
}