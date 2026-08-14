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
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
// Global

// Main Function
void solve() {
    int n; cin>>n;
    vi a(n); fr(i,n) cin>>a[i];
    auto _random = [&](int num){
        int res = 0;
        for(auto& it: a){
            if(it<=num) res+=(num-it);
            else
            res+=min(it%num,num-(it%num));
        }
        return res;
    };
    int ans = LINF;
    set<int> st = {2};

    auto add_factors = [&](int x) {
        if(x <= 1) return;

        for(int i = 2; 1LL * i * i <= x; i += (i == 2 ? 1 : 2)) {
            if(x % i == 0) {
                st.insert(i);
                while(x % i == 0)
                    x /= i;
            }
        }

        if(x > 1)
            st.insert(x);
    };

    fr(_, 100) {
        int x = a[rng() % n];

        add_factors(x - 1);
        add_factors(x);
        add_factors(x + 1);
    }
    for(auto& it: st) ans = min(ans,_random(it));
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}