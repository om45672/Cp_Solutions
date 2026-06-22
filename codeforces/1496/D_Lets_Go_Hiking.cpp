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
int n;
vi p;
// Main Function
void solve() {
    cin >> n;
    p.resize(n + 1);
    rep(i, 1, n) cin >> p[i];
    vi d(n + 1);
    for (int i = 2; i <= n;++i)
        d[i] = (p[i - 1] < p[i]);
    int maxi = 0, cnt = 0;
    for (int l = 2, r = 2; l <= n;l=r=r+1){
        int o = d[l];
        while(r+1<=n and o==d[r+1])
            ++r;
        int len = r - l + 2;
        if(len>maxi)
            maxi = len, cnt = 1;
        else if(len==maxi)
            ++cnt;
    }
    if(cnt!=2 or (maxi&1)==0)
        print(0);
    int ok = false;
    for (int i = 3; i <= n and !ok;++i){
        if(d[i-1] and !d[i]){
            int l = i - 1, r = i;
            while(l>2 and d[l-1])
                --l;
            while(r<n and !d[r+1])
                ++r;
            if((i-1)-(l-1)+1==maxi and r-(i-1)+1==maxi)
                print(1);
        }
    }
    print(0);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}