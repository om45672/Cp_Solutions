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
/*
    bs on n and for a particular n i have to find the number of ways
    using some maths
    if no. of ways >=m yes eles no;
    x,x*2,x*4,x*8
    x*8<=54
    x = 6 of *2 types
    3*3 of *3 types 
    and so on so chk is 1e5  done
*/
// Main Function
void solve() {
    int m;
    cin >> m;
    int low = 0, high = 1e18;
    auto chk = [&](int mid) -> bool
    {
        int ways = 0;
        for (int i = 2; i * i * i <= mid;++i){
            ways += (mid / (i * i * i));
        }
        return ways>=m;
    };
    while(low<=high){
        int mid = (low + high) >> 1;
        if(chk(mid))
            high = mid - 1;
        else
            low = mid + 1;
    }
    int ways = 0;
    for (int i = 2; i * i * i <= low;++i){
        ways += (low / (i * i * i));
    }
    if(ways==m)
        print(low);
    print(-1);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}