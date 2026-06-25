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
#define N 1010
int n, k,ans;
int v[10][N], pos[10][N], best[N];
vi g[N];
bool used[N];
void dfs(int node){
    used[node] = 1;
    for(auto& it: g[node]){
        if(!used[it]) dfs(it);
        best[node] = max(best[node], best[it] + 1);
    }
    best[node] = max(best[node], 1LL);
    ans = max(ans, best[node]);
}
// Main Function
void solve() {
    cin >> n >> k;
    rep(i,1,k) rep(j,1,n){
        cin >> v[i][j];
        pos[i][v[i][j]] = j;
    }
    rep(i,1,n) rep(j,1,n){
        if(i==j)
            continue;
        bool ok = 1;
        rep(x, 1, k) if (pos[x][i] >= pos[x][j]) ok = 0;
        if(ok)
            g[i].pb(j);
    }
    ans = 0;
    rep(i, 1, n) if (!used[i]) dfs(i);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}