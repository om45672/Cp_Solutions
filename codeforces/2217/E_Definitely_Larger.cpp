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
    vi p(n), d(n);
    fr(i, n) cin >> p[i];
    fr(i, n) cin >> d[i];
    vi order(n);
    iota(all(order), 0);
    sort(all(order), [&](int i, int j) {
        return p[i]>p[j];
    });
    vi ans;
    for(auto& i: order){
        int cnt = 0;
        for(auto& it: ans)
            cnt += it > i;
        if(d[i]>cnt)
            print(-1);
        int need = cnt - d[i];
        int greater = 0;
        int posi = sz(ans);
        fr(j,sz(ans)){
            if(ans[j]>i){
                if(greater==need){
                    posi = j;
                    break;
                }
                greater++;
            }
        }
        ans.insert(begin(ans) + posi, i);
    }
    vi q(n);
    fr(i, n) q[ans[i]] = i + 1;
    fr(i, n) cout << q[i] << " \n"[i==n-1];
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}