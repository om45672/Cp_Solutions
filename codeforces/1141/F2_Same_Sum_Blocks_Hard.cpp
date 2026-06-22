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
vector<pii> get(vector<pii>& arr){
    int n = arr.size();
    sort(all(arr), [&](const auto& i,const auto& j)
         { return i.ss < j.ss; });
    int end = -1;
    vector<pii> ans;
    for(auto& [x,y]: arr){
        if(x>end){
            end = y;
            ans.pb({x, y});
        }
    }
    return ans;
}
// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    fr(i, n) cin >> a[i];
    map<int, vector<pii>> mpp;
    fr(i,n){
        int curr = 0;
        rep(j,i,n-1){
            curr += a[j];
            mpp[curr].pb({i+1, j+1});
        }
    }
    int maxi = 0;
    vector<pii> ans;
    for(auto& [sum,vec]: mpp){
        const auto &res = get(vec);
        if(sz(res)>maxi){
            maxi = sz(res);
            ans = res;
        }
    }
    cout << sz(ans) << '\n';
    for(auto& [x,y]: ans)
        cout << x << " " << y << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}