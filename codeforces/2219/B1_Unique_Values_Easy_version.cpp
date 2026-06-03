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
int query(vi& a){
    cout << "? " << sz(a);
    for (auto &it: a)
        cout << " " << it+1;
    cout << endl;
    int x;
    cin >> x;
    return x;
}
// Main Function
void solve() {
    int n;
    cin >> n;
    vi ans;
    fr(z,3){
        int low = 0, high = ans.empty() ? 2 * n : ans.back() - 1;
        while(low<=high){
            int mid = (low + high) >> 1;
            auto temp = ans;
            fr(i, mid + 1) temp.pb(i);
            if(query(temp)%2!=sz(temp)%2)
                high = mid - 1;
            else
                low = mid + 1;
        }
        ans.pb(low);
    }
    cout << "! " << ans[2] + 1 << " " << ans[1] + 1 << " " << ans[0] + 1 << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}