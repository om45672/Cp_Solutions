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
    int x, y;
    cin >> x >> y;
    if(x>y)
        print("NO");
    if(x==0 and (y%2==0))
        print("NO");
    map<int,map<int,bool>> mpp;
    int n = x + y;
    int odd = (n + 1) / 2,
    even = n - odd;
    vector<pii> ans;
    rep(i, 1, n - 1) mpp[i][i + 1] = 1,ans.pb({i,i+1});
    int remap = n - 1;
    while(1){
        if((odd==y) and (even==x))
            break;
        if(remap<=1)
            break;
        mpp[remap][remap + 1] = 0;
        odd++;
        even--;
        mpp[remap - 1][remap + 1] = 1;
        ans.pb({remap - 1, remap + 1});
        remap -= 2;
    }
    if((odd!=y) and (even!=x))
        print("NO");
    yes;
    for(auto& [x,y]: ans){
        if(mpp[x][y]==1)
            cout << x << " " << y<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}