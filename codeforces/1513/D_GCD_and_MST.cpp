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
    int n,p;
    cin >> n >> p;
    vi a(n);
    vector<pii> arr(n);
    fr(i,n){
        cin >> a[i];
        arr[i] = {a[i], i};
    }
    sort(all(arr));
    vi vis(n - 1, 0);
    int ans = 0, done = 0;
    for(auto& [val,idx]: arr){
        if(val>=p)
            break;
        int l = idx;
        while(l>0 and !vis[l-1] and a[l-1]%val==0){
            vis[l - 1] = 1;
            ans += val;
            done++;
            --l;
        }
        int r = idx;
        while(r<n-1 and !vis[r] and a[r+1]%val==0){
            vis[r] = 1;
            ans += val;
            done ++ ;
            ++r;
        }
    }
    ans += (n - 1 - done) * p;
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}