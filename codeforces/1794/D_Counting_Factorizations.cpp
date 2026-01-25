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
const int MOD = 998244353;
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
bool is_prime(int n){
    if(n==1) return 0;
    for(int i=2;i*i<=n;++i) if(n%i==0) return 0;
    return 1;
}
int power(int b,int e){
    int res = 1;
    while(e){
        if(e&1) res = res*b%MOD;
        b = b*b%MOD;
        e>>=1;
    }
    return res;
}
vector<pii> primes;
const int MAXN = 5050;
int dp[MAXN][MAXN];
int fact[MAXN],fact_inv[MAXN];
int f(int x,int y){
    int& res =dp[x][y];
    if(res>=0) return res;
    if(x==sz(primes)) return res = (y==0);
    res = fact_inv[primes[x].ss]*f(x+1,y)%MOD;
    if(y>0) res = (res+fact_inv[primes[x].ss-1]*f(x+1,y-1))%MOD;
    return res;
}
// Main Function
void solve() {
    int n; 
    cin>>n;
    vi a(2*n);
    for(auto& it: a) cin>>it;
    sort(all(a));
    vector<pii> comp_a;
    fr(i,2*n){
        if(sz(comp_a)==0 or comp_a.back().ff!=a[i]) comp_a.pb({a[i],1});
        else comp_a.back().second++;
    }
    fact[0] = 1;
    rep(i,1,MAXN-1) fact[i] = fact[i-1]*i%MOD;
    fact_inv[0] = 1;
    fr(i,MAXN) fact_inv[i] = power(fact[i],MOD-2);
    for(auto& [x,y]: comp_a){
        if(is_prime(x)) primes.pb({x,y});
    }
    memset(dp,-1,sizeof dp);
    int res = f(0,n);
    for(auto& [x,y]: comp_a){
        if(!is_prime(x)) res = res*fact_inv[y]%MOD;
    }
    res = res*fact[n]%MOD;
    cout<<res<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}