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

// Main Function
void solve() {
    int n,k; cin>>n>>k;
    vi x(n),h(n);
    fr(i,n) cin>>x[i]>>h[i];
    int a0 = x[0]+h[0];
    int an = x[n-1]+h[n-1];
    if(a0>=an) print(0);
    int d = an-a0;
    if(d>=n) print(-1);
    vi cnt(d,0);
    cnt[0] = LINF;
    for(int j=1;j<n-1;++j){
        int v = x[j]+h[j];
        if(v>a0 and v<an){
            int t = v-a0;
            if(cnt[t-1]){
                --cnt[t-1];
                ++cnt[t];
            }
        }
    }
    if(cnt[d-1]>k) print(d);
    print(-1);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}