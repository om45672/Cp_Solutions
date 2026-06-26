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
    int n, m;
    cin >> n >> m;
    vi a(n);
    vector<vi> pos(m);
    fr(i, n){
        cin >> a[i];
        pos[a[i]%m].pb(i);
    }
    queue<pii> q;
    int lim = n / m;
    int ans = 0;
    fr(t,2*m){
        int r = t % m;
        while(sz(pos[r])>lim){
            int idx = pos[r].back();
            pos[r].pop_back();
            q.push({idx, r});
        }
        while(!q.empty() and pos[r].size()<lim){
            auto [idx, old] = q.front();
            q.pop();
            int add = (r - old + m) % m;
            a[idx] += add;
            ans += add;
            pos[r].pb(idx);
        }
    }
    cout << ans << '\n';
    for(auto& it: a)
        cout << it << " ";
    cout << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}