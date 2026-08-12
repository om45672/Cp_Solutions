#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/hash_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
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

struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(const pii& p) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();

        return splitmix64(p.first + FIXED_RANDOM) ^
               (splitmix64(p.second + FIXED_RANDOM) << 1);
    }
};


// Global
// The greatest technique of all time :)))
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n),b(n);
    fr(i,n) cin>>a[i];
    fr(i,n) cin>>b[i];
    vi suffa=a,suffb=b;
    suffa.pb(0),suffb.pb(0);
    for(int i=n-1;i>=0;--i){
        suffa[i] = gcd(suffa[i],suffa[i+1]);
        suffb[i] = gcd(suffb[i],suffb[i+1]);
    }

    gp_hash_table<pii,int,custom_hash> curr,nxt;

    int maxi = 0,cnt=0;
    int pa = 0,pb=0;
    fr(i,n){
        nxt.clear();
        curr[{pa,pb}]++;
        for(auto& [p,f]: curr){
            int na = gcd(p.ff,b[i]);
            int nb = gcd(p.ss,a[i]);
            int sum = gcd(na,suffa[i+1])+gcd(nb,suffb[i+1]);
            if(sum>maxi){
                maxi = sum;
                cnt = f;
            } else if(sum==maxi) cnt+=f;
            nxt[{na,nb}]+=f;
        }
        curr.swap(nxt);
        pa = gcd(pa,a[i]);
        pb = gcd(pb,b[i]);
    }
    cout<<maxi<<" "<<cnt<<endl;
}


signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}