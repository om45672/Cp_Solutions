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
const int mod = 676767677;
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
inline int add(int x,int y){
    return (x + y) % mod;
}
inline int mul(int x,int y){
    return (x * y) % mod;
}
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    vector<vi> time(m + 1);
    vi b(n);
    int sitted = 0;
    fr(i,n){
        cin >> b[i];
        time[b[i]].pb(i);
        sitted += b[i] == 0;
    }
    int ways = 1;
    for (int t = 1; t < m;++t){
        auto &vec = time[t];
        if(vec.empty())
            continue;
        int curr = 1;
        bool ok = 0;
        for(auto& i: vec){
            int mini = LINF;
            if(i)
                mini = min(mini, b[i - 1]);
            if(i<n-1)
                mini = min(mini, b[i + 1]);

            if(mini<t-1)
                ways = mul(ways, sz(time[t - 1]));
            else if(mini==t-1)
                ways = mul(ways, sitted);
            else
                print(0);
        }
        sitted += sz(vec);
    }
    print(ways);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}