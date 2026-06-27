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
vector<vector<char>> grid;
int n, m;
int x, y;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
bool isValid(int i,int j){
    return (i >= 0 and i < n and j >= 0 and j < m);
}
void dfs(int i,int j){  
    fr(a,4){
        int ni = i + dx[a];
        int nj = j + dy[a];
        if(!isValid(ni,nj) or grid[ni][nj]!='.')
            continue;
        int cnt = 0;
        fr(b,4){
            int nni = ni + dx[b];
            int nnj = nj + dy[b];
            if(isValid(nni,nnj) and grid[nni][nnj]=='.')
                cnt++;
        }
        if(cnt<=1){
            grid[ni][nj] = '+';
            dfs(ni, nj);
        }
    }
}
// Main Function
void solve() {
    cin >> n >> m;
    grid.assign(n, vector<char>(m));
    fr(i, n) fr(j, m){
        cin >> grid[i][j];
        if(grid[i][j]=='L'){
            x = i, y = j;
        }
    }
    dfs(x, y);
    fr(i, n){
        fr(j, m) cout << grid[i][j];
        cout << '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}