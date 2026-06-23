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
    vector<vi> a(n, vi(n));
    fr(i, n) fr(j, n) cin >> a[i][j];
    vector<vi> score(n, vi(n, 0));
    vector<int> diag1(2*n + 5); 
    vector<int> diag2(2*n + 5);
    fr(i,n){
        fr(j,n){
            diag1[i - j + n] += a[i][j];
            diag2[i + j] += a[i][j];
        }
    }
    int odd = -LINF, even = -LINF;
    pii codd = {-1, -1}, ceven = {-1, -1};
    fr(i,n) fr(j,n){
        int curr = diag1[i - j + n] + diag2[i + j] - a[i][j];
        if((i+j)&1){
            if(curr>odd){
                odd = curr;
                codd = {i + 1, j + 1};
            }
        } else{
            if(curr>even){
                even = curr;
                ceven = {i + 1, j + 1};
            }
        }
    }
    cout << odd + even << '\n';
    cout << codd.ff << " " << codd.ss << " " << ceven.ff<<" " << ceven.ss << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}