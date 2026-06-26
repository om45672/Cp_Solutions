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
    int x[2], y[2];
    cin >> x[0] >> y[0];
    cin >> x[1] >> y[1];
    int n;
    cin >> n;
    string s;
    cin >> s;
    vector<pii> pref(n + 1);
    pref[0] = {0, 0};
    fr(i,n){
        pref[i + 1] = pref[i];
        if(s[i]=='U') pref[i + 1].ss++;
        if(s[i]=='D') pref[i + 1].ss--;
        if(s[i]=='L') pref[i + 1].ff--;
        if(s[i]=='R') pref[i + 1].ff++;
    }
    int tx = pref[n].ff, ty = pref[n].ss;
    int low = 0, high = LINF;
    auto chk = [&](int mid) -> bool {
        int q = mid/n;
        int r = mid % n;
        int currx = x[0] + q * tx + pref[r].ff;
        int curry = y[0] + q * ty + pref[r].ss;
        int dist = abs(x[1] - currx) + abs(y[1] - curry);
        return dist <= mid;
    };
    int ans = -1;
    while(low<=high){
        int mid = (low + high) >> 1;
        if(chk(mid)){
            ans = mid;
            high = mid - 1;
        }
        else
            low = mid + 1;
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}