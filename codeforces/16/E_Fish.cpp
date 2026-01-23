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
#define nc2(x) x*(x-1)/2
// Global
const int N = 18;
int n;
double p[N][N];
double dp[1<<N];

// Main Function
void solve() {
    cin>>n;
    fr(i,n) fr(j,n) cin>>p[i][j];
    int FULL = (1<<n)-1;
    dp[FULL] = 1.0;
    for(int mask = FULL;mask;mask--){
        int k = __builtin_popcount(mask);
        if(k<=1) continue;
        double total = k*(k-1)/2.0;
        fr(i,n){
            if(!(mask&(1<<i))) continue;
            for(int j=i+1;j<n;++j){
                if(!(mask&(1<<j))) continue;
                dp[mask^(1<<j)]+=dp[mask]*p[i][j]/total;
                dp[mask^(1<<i)]+=dp[mask]*p[j][i]/total;
            }
        }
    }
    cout<<fixed<<setprecision(6);
    fr(i,n) cout<<dp[1<<i]<<" \n"[i==n-1];
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}