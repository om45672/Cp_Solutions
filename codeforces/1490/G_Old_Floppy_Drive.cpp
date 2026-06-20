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
    int n, m;
    cin >> n >> m;
    vi a(n);
    vi pref(n);
    int maxi = 0;
    fr(i, n){
        cin >> a[i];
        pref[i] = a[i];
        if(i)
            pref[i] += pref[i - 1];
        maxi = max(maxi, pref[i]);
    }
    vi ans;
    vi pos(n);
    pos[0] = pref[0];
    for(int i=1;i<n;++i){
        pos[i] = max(pos[i - 1], pref[i]);
    }
    fr(i, m){
        int x;
        cin >> x;
        if(pref.back()<=0){
            if(maxi>0 and x<=maxi){
                ans.pb(lower_bound(all(pos), x) - begin(pos));
            } else
                ans.pb(-1);
        } else{
            assert(pref.back() > 0);
            assert(maxi > 0);
            if(x<=maxi){
                 ans.pb(lower_bound(all(pos), x) - begin(pos));
                 continue;
            }
            int res = 0;
            int times = (x - maxi + pref.back() - 1) / pref.back();
            res += times * n;
            int rem = x - (times * pref.back());
            int idx = lower_bound(all(pos), rem) - begin(pos);
            ans.pb(res + idx);
        }
    }
    fr(i, m) cout << ans[i] << " \n"[i == m - 1];
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}