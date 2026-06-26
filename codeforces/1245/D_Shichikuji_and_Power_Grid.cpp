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

// Main Function
void solve() {
    int n;
    cin >> n;
    vi x(n),y(n);
    fr(i, n) cin >> x[i] >> y[i];
    vi c(n), k(n);
    fr(I, n) cin >> c[I];
    fr(I, n) cin >> k[I];
    ++n;
    vi p(n, -1);
    vi d(n, INF);
    vi used(n);
    fr(i, n - 1) d[i] = c[i], p[i] = n - 1;
    used[n - 1] = 1;
    int ans = 0;
    vi vv;
    vector<pii> ee;
    fr(_,n-1){
        int v = -1;
        fr(i, n) if (!used[i] and (v == -1 or d[v] > d[i])) v = i;

        if(p[v] == n-1)
            vv.pb(v + 1);
        else
            ee.pb({v + 1, p[v] + 1});
        ans += d[v];
        used[v] = 1;
        fr(i,n) if(!used[i]){
            int dist = (k[v] + k[i]) * (abs(x[v] - x[i]) + abs(y[v] - y[i]));
            if(dist<d[i]){
                d[i] = dist;
                p[i] = v;
            }
        }
    }
    cout << ans << '\n';
    cout << sz(vv) << '\n';
    for(auto& it: vv)
        cout << it << " ";
    cout << '\n';
    cout << sz(ee) << '\n';
    for(auto& it: ee)
        cout << it.ff << " " << it.ss << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}