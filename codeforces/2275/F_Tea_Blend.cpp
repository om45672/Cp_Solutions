// #pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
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
using pii = pair<uint64_t,uint64_t>;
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

// Global
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
uint64_t custom_hash(uint64_t x) {
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;
    return x;
}
const int N = 1e6+5;
int spf[N];
pii val[N];
vi p;
void sieve(){
    for(int i=2;i<N;++i){
        if(!spf[i]){
            spf[i] = i;
            p.pb(i);
            val[i] = {custom_hash(rng()),custom_hash(rng())};
        }
        for(auto& it: p){
            if(it>spf[i] or 1LL*it*i>=N) break;
            spf[i*it] = it;
        }
    }
}
int n;
// Main Function
void solve() {
    cin>>n;
    vector<pii> a(n);
    map<pii,uint64_t> mpp;
    fr(i,n){
        int x; cin>>x;
        int rem1 = 0,rem2=0;
        while(x>1){
            int sp = spf[x];
            int cnt = 0;
            while(x%sp==0){
                cnt++;
                x/=sp;
            }
            if(cnt&1){
                rem1^=val[sp].ff;
                rem2^=val[sp].ss;
            }
        }
        a[i] ={rem1,rem2};
        mpp[{rem1,rem2}]++;
    }
    uint64_t ans = 0,curr1=0,curr2=0;
    fr(i,n){
        curr1^=a[i].ff;
        curr2^=a[i].ss;
        ans+=mpp[{curr1,curr2}];
    }
    print(ans);
}

signed main() {
    OmPatel();
    sieve();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}