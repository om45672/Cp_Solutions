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
inline int add(int x,int y){
    return (x+y)%MOD;
}
int n;
string s;
vector<int> freq;
using T = tuple<int,int,int>;
vector<T> dp;
vi seen;
T f(int start) {
    if (start == n) return {1, 0, 0};
    if (seen[start]) return dp[start];
    seen[start] = 1;
    int ways = 0;
    int maxi = 0;
    int mini = INF;
    int all = INF;
    for (int j = start; j < n; ++j) {
        all = min(all, freq[s[j] - 'a']);
        int len = j - start + 1;
        if (len > all) break; 
        auto [w, mx, mn] = f(j + 1);
        ways = add(ways, w);
        maxi = max(maxi, max(mx, len));
        mini = min(mini, 1 + mn);
    }

    dp[start] = {ways, maxi, mini};
    return dp[start];
}

// Main Function
void solve() {
    freq.assign(26,0);
    cin>>n;
    cin>>s;
    for(auto& it: freq) cin>>it;
    dp.assign(n+1, {0,0,0});
    seen.assign(n+1, 0);
    auto [ways,maxi,mini] = f(0);
    cout<<ways<<'\n'<<maxi<<'\n'<<mini<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}
