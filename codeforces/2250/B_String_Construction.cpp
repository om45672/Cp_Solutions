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
    int n,k; cin>>n>>k;
    std::__cxx11::basic_string<char> s;
    if(k>n-2) print(-1);
    int zero = (n+1)/2;
    int one = k-zero;
    int zero_pair = (k+1)/2;
    int one_pair = k-zero_pair;
    fr(i,zero_pair+1) s.pb('0'),zero--;
    fr(i,one_pair+1) s.pb('1'),one--;
    while(sz(s)<n){
        if(s.back()=='0'){
            if(one==0) reverse(all(s));
            else s.pb('1'),one--;
        }
        else{
            if(zero==0) reverse(all(s));
            else s.pb('0'),zero--;
        }
    }
    print(s);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}