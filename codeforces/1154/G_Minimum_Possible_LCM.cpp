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
#define N 10000001
// Global
int a[N] = {0};
// Main Function
void solve() {
    int n;
    cin >> n;
    int b[n];
    fr(i, n) cin >> b[i];
    int ans = b[0]*b[1],x=1,y=2;
    for (int i = 0; i < n;++i){
        if(a[b[i]]==0)
            a[b[i]] = i + 1;
        else if(ans>b[i]){
            ans = b[i];
            x = a[b[i]];
            y = i + 1;
        }
    }
    for (int i = 1; i < N;++i){
        vi v;
        for (int j = i; j < N;j+=i) if(a[j])
                v.pb(a[j]);
        if(sz(v)>1 and ans>(b[v[0]-1]*b[v[1]-1])/i){
            ans = (b[v[0] - 1] * b[v[1] - 1]) / i;
            x = v[0];
            y = v[1];
        }
    }
    if(x>y)
        swap(x, y);
    cout << x << " " << y << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}