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
    int n;
    cin >> n;
    string s;
    cin >> s;
    /*
        %3(
            1 -> x
            2 -> 1-x
            0 -> 01/10
        )
    */
    int total = n * (n + 1) / 2;
    map<int, int> mpp;
    int curr = 0;
    mpp[curr] = 1;
    for(auto& it: s){
        curr = (curr + it - '0' + 1) % 3;
        total -= mpp[curr];
        mpp[curr]++;
    }
    int alt = 1;
    for (int i = 1; i < n;i++){
        if(s[i]!=s[i-1])
            alt++;
        else{
            if(alt>=3){
                int fac = (alt - 1) / 2;
                total -= fac * (alt - fac - 1);
            }
            alt = 1;
        }
    }
    if(alt>=3){
        int fac = (alt - 1) / 2;
        total -= fac * (alt - fac - 1);
    }
    print(total);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}