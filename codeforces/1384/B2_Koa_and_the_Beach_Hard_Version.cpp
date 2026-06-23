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
int n,k,l;
vi a;
// Main Function
void solve() {
    cin >> n >> k >> l;
    a.resize(n + 1);
    rep(i, 1, n) cin >> a[i];
    bool poss = 1, down = 1;
    int v = k;
    rep(i,1,n){
        int m = l - a[i];
        if(m<0){
            poss = false;
            break;
        }
        if(m>=k){
            down = true;
            v = k;
            continue;
        }
        if(down){
            v = min(v - 1, m);
            if(v<0){
                down = false;
                v = 1;
                if(v>m){
                    poss = false;
                    break;
                }
            }
        } else{
            ++v;
            if(v>m){
                poss = false;
                break;
            }
        }
    }
    poss ? yes : no;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}