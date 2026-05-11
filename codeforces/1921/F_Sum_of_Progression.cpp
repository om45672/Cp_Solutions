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
    int n, q;
    cin >> n >> q;
    vi a(n);
    fr(i, n) cin >> a[i];
    a.insert(begin(a),-1);
    int N = sqrt(n);
    vector<vi> pref(N + 1, vi(n + 1)), mul(N + 1, vi(n + 1));
    rep(i,1,N) rep(j,1,n){
        pref[i][j] = a[j];
        mul[i][j] = a[j]*j;
        if(j>i){
            pref[i][j] += pref[i][j - i];
            mul[i][j] += mul[i][j - i];
        }
    }
    while(q--){
        int s, d, k;
        cin >> s >> d >> k;
        int res = 0;
        if(d>=N){
            int cnt = 1;
            for (int i = s;k-->0;i+=d){
                res += a[i]*cnt++;
            }
        } else{
            int e = s + (k - 1) * d;
            int sa = pref[d][e] - (s > d ? pref[d][s - d] : 0);
            int sm = mul[d][e] - (s > d ? mul[d][s - d] : 0);
            res = (sm - sa * (s - d)) / d;
        }
        cout << res << " ";
    }
    cout << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}