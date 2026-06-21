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
int n;
vi b, in_b;
// Main Function
void solve() {
    cin >> n;
    b.resize(n);
    in_b.assign(2 * n + 1, 0);
    fr(i, n) cin >> b[i],in_b[b[i]]=1;
    vi a;
    rep(i, 1, 2 * n) if (!in_b[i]) a.pb(i);

    int left = -1, right = -1;
    int low = 0, high = n - 1;

    auto sm = [&](int mid) -> bool {
        int idx = n-1;
        for (int i = mid; i >= 0;--i){
            if(b[i]>a[idx])
                return 0;
            idx--;
        }
        return 1;
    };
    auto gr = [&](int mid) -> bool {
        int idx = n-1;
        for (int i = mid; i >= 0;--i){
            if(a[i]>b[idx])
                return 0;
            idx--;
        }
        return 1;
    };
    while(low<=high){
        int mid = (low + high) >> 1;
        if(sm(mid)){
            left = mid;
            low = mid + 1;
        } else
            high = mid - 1;
    }
    low = 0, high = n - 1;
    while(low<=high){
        int mid = (low + high) >> 1;
        if(gr(mid)){
            right = mid;
            low = mid + 1;
        } else
            high = mid - 1;
    }
    int ans = max(0LL, left + right - n + 3);

    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}