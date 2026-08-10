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
    int n; cin>>n;
    string s; cin>>s;
    int ans = 0;
    for(int mask = 0; mask < 4; ++mask){
        int f = mask & 1;
        int sec = (mask >> 1) & 1;
        if(s[0] == '?' || (s[0] - '0' == f)){
            if(s[1] == '?' || (s[1] - '0' == sec)){
                string t = s;
                t[0] = char('0' + f);
                t[1] = char('0' + sec);
                bool flag = true;
                for(int i = 2; i < n; ++i){
                    if(t[i] == '?')
                        t[i] = (t[i-2] == '0' ? '1' : '0');

                    if(t[i] == t[i-2]){
                        flag = false;
                        break;
                    }
                }
                ans += flag;
            }
        }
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