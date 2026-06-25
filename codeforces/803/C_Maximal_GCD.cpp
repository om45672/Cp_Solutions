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
int n, k;
void chk(int d){
    __int128 sum = (__int128)d * k * (k - 1) / 2;
    if(sum>n)
        return;
    int rem = n - (int)sum;
    if(rem<=(k-1)*d)
        return;
    rep(i, 1, k - 1) cout << i * d << " ";
    cout << rem << '\n';
    exit(0);
}
// Main Function
void solve() {
    cin >> n >> k;
    if(k==1)
        print(n);
    vi divs = {1};
    for (int i = 2; i * i <=n;++i){
        if(n%i==0){
            int sec = n / i;
            divs.pb(i);
            if(i!=sec)
                divs.pb(sec);
        }
    }
    sort(rall(divs));
    for(auto& it: divs) chk(it);
    print(-1);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}