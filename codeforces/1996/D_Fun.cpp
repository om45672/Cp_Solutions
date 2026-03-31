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

/*

   too much maths.....................

*/
int get(int n,int x,int b,int c){
    if(b*c>n)
        return 0;
    int maxi1 = x - b - c;
    if(maxi1<=0)
        return 0;
    int maxi2 = (n - b * c) / (b + c);
    int maxi = min(maxi1, maxi2);
    if(maxi<1)
        return 0;
    return maxi;
}
// Main Function
void solve() {
    int n,x;
    cin >> n >> x;
    int ans = 0;
    rep(b,1,n) rep(c,1,n/b){
        int num = b + c + (b * c);
        if(num>n)
            continue;
        ans += get(n, x, b, c);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}