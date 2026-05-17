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
    vector<pii> points(n);
    vi col(n);
    fr(i,n){
        auto &[x, y] = points[i];
        cin >> x >> y;
        col[i] = y;
    }
    sort(all(col));
    col.erase(unique(all(col)), end(col));
    sort(all(points));
    vi mini(n), maxi(n);
    mini.back() = maxi.back() = points.back().ss;
    per(i,n-2,0){
        mini[i] = min(mini[i + 1], points[i].ss);
        maxi[i] = max(maxi[i + 1], points[i].ss);
    }
    int ans = 0;
    int minileft = points[0].ss, maxileft = points[0].ss;
    fr(i,n-1){
        auto [x, y] = points[i];
        minileft = min(minileft, y);
        maxileft = max(maxileft, y);
        if(x!=points[i+1].ff){
            int low = max(minileft, mini[i + 1]);
            int high = min(maxileft, maxi[i + 1]);
            if(low<high){
                ans += lower_bound(all(col), high) - lower_bound(all(col), low);
            }
        }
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