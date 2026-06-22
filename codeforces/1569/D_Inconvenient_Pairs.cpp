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
int n, m, k;
vi x, y;
vector<pii> points;
// Main Function
void solve() {
    cin >> n >> m >> k;
    x.resize(n);
    fr(i, n) cin >> x[i];
    y.resize(m);
    fr(i, m) cin >> y[i];
    points.resize(k);
    for(auto& [x,y]: points){
        cin >> x >> y;
    }
    int ans = 0;
    fr(i,2){
        vi cnty(m, 0);
        sort(all(points));
        vector<pii> bord(k);
        int u = 0;
        while(u<k){
            int v = u;
            while(v<k and points[v].ff==points[u].ff)
                v++;
            rep(i,u,v-1){
                int r = lower_bound(all(y), points[i].ss) - begin(y);
                int l = r;
                if(y[l]>points[i].ss)
                    --l;
                bord[i] = {l, r};
            }
            rep(i, u, v - 1) if (bord[i].ff < bord[i].ss) ans += cnty[bord[i].ff];
            rep(i, u, v - 1) if (bord[i].ff < bord[i].ss) cnty[bord[i].ff]++;
            u = v;
        }
        fr(i, k) swap(points[i].ff, points[i].ss);
        swap(x, y);
        swap(n, m);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}