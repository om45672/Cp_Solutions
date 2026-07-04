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
int n,m;
vector<pii> rob, light;
const int N = 1e6 + 4;
// Main Function
void solve() {
    cin >> n >> m;
    rob.resize(n);
    light.resize(m);
    for(auto& [x,y]: rob)
        cin >> x >> y;
    for(auto& [x,y]: light)
        cin >> x >> y;
    vi r(N,0);
    fr(i,n){
        auto [a, b] = rob[i];
        fr(j,m){
            auto [c, d] = light[j];
            if(a<=c and b<=d){
                int x = c - a;
                int y = d - b + 1;
                r[x] = max(r[x], y);
            }
        }
    }
    for (int i = N - 2; i >= 0;--i)
        r[i] = max(r[i], r[i + 1]);
    int ans = LINF;
    fr(i, N) ans = min(ans, i + r[i]);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}