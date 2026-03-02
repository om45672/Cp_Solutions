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

// Global

// Main Function
void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<vi> a(n, vi(m));
    fr(i, n) fr(j, m) cin >> a[i][j];
    vector<multiset<int>> cols(m);
    vi best(m, 0);
    int l = 0, len = 0;
    for (int r = 0; r < n;++r){
        for (int j = 0; j < m;++j)
            cols[j].insert(a[r][j]);
        while(1){
            int sum = 0;
            for (int j = 0; j < m;++j)
                if(!cols[j].empty())
                    sum += *cols[j].rbegin();
            if(sum<=k)
                break;
            for (int j = 0; j < m;++j)
                cols[j].erase(cols[j].find(a[l][j]));
            ++l;
        }
        if(r-l+1>len){
            len = r - l + 1;
            for (int j = 0; j < m;++j){
                best[j] = cols[j].empty() ? 0 : *cols[j].rbegin();
            }
        }
    }
    for (int i = 0; i < m;++i)
        cout << best[i] << " \n"[i == m - 1];
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}