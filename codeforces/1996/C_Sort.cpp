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
// #define pb push_back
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
    int n,q;
    cin >> n>>q;
    string a, b;
    cin >> a >> b;
    vector<vi> pa(n + 1,vi(26,0)), pb(n + 1,vi(26,0));
    for (int i = 0; i < n;++i){
        if(i){
            pa[i] = pa[i - 1];
            pb[i] = pb[i - 1];
        }
        pa[i][a[i] - 'a']++;
        pb[i][b[i] - 'a']++;
    }
    auto get = [&](int l, int r)
    {
        auto aa = pa[r];
        auto bb = pb[r];
        if(l)
        {
            fr(i, 26) aa[i] -= pa[l - 1][i],bb[i]-=pb[l-1][i];
        }
        int ans = 0;
        fr(i, 26) ans += abs(aa[i] - bb[i]);
        return ans/2;
    };
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        --l, --r;
        cout << get(l, r) << endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}