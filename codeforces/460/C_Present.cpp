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
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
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
    int n, m, w;
    cin >> n >> m >> w;
    vi a(n);
    int mini = LINF;
    fr(i, n) cin >> a[i],mini = min(mini,a[i]);
    int low = mini, high = low+m;
    auto chk = [&](int mid) -> bool
    {
        vi diff(n + 1, 0);
        int used = 0, curr = 0;
        fr(i,n){
            curr += diff[i];
            int height = a[i] + curr;
            if(height<mid){
                int need = mid - height;
                used += need;
                if(used>m)
                    return 0;
                curr += need;
                if(i+w<n)
                    diff[i + w] -= need;
            }
        }
        return 1;
    };
    while(low<=high){
        int mid = (low + high) >> 1;
        if(chk(mid))
            low = mid + 1;
        else
            high = mid - 1;
    }
    print(high);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}