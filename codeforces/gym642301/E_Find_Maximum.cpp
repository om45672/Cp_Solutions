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
#define vf views::filter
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
int get(int num){
    int ans = 0;
    while(num > 0){
        ans += num % 3 + 1;
        num /= 3;
    }
    return ans;
}
int f(int l,int r){
    if(l>r) return 0;
    int ans = 0;
    if (l == 0) {
        ans = 1;
        l++;
    }
    if(abs(l-r)<=3){
        rep(i,l,r) ans = max(ans,get(i));
        return ans;
    }
    while(l<=r and l%3!=0){
        ans = max(ans,get(l));
        l++;
    }
    while(l<=r and r%3!=2){
        ans = max(ans,get(r));
        r--;
    }
    if(l<=r){
        ans = max(ans,3+f(l/3,r/3));
    }
    return ans;
}
// Main Function
void solve() {
    int ans = 0;
    int l,r; cin>>l>>r;
   print(f(l,r));
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}