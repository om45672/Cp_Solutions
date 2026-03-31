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
    int n, k;
    cin >> n >> k;
    vi a(n), b(n);
    fr(i, n) cin >> a[i];
    fr(i, n) cin >> b[i];
    int ans = 0;
    vi order(n);
    iota(all(order), 0);
    sort(all(order), [&](int i, int j)
         { return a[i] > a[j]; });
    int low = 0, high = INF;
    auto chk = [&](int mid){
        int steps = 0;
        for(auto& i: order){
            if(a[i]<mid)
                break;
            steps += (a[i]-mid) / b[i]+1;
        }
        return steps >= k;
    };
    while(low<=high){
        int mid = (low + high) >> 1;
        if(chk(mid))
            low = mid + 1;
        else
            high = mid - 1;
    }
    int ops = 0;
    for(auto& i: order){
        if(a[i]<=high)
            break;
        int t = (a[i] - low) / b[i]+1;
        ops += t;
        ans += a[i] * t;
        int cut = t * (t - 1) / 2;
        cut *= b[i];
        ans -= cut;
    }
    ans += max(0LL,(k - ops)) * max(0LL,high);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}