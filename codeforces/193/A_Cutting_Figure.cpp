#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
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
int n, m;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
vector<vi> vis;
bool get(vector<vector<char>> &grid) {
    fr(i, n) fr(j, m) vis[i][j] = 0;
    bool flag = 0;
    fr(i,n){
        fr(j,m){
            if(grid[i][j]=='#' and !vis[i][j]){
                if(flag)
                    return 1;
                flag = 1;
                queue<pii> q;
                q.push({i, j});
                while(!q.empty()){
                    auto [x, y] = q.front();
                    q.pop();
                    if(vis[x][y])
                        continue;
                    vis[x][y] = 1;
                    fr(k,4){
                        int nx = x + dx[k];
                        int ny = y + dy[k];
                        if(nx>=0 and nx<n and ny>=0 and ny<m and !vis[nx][ny] and grid[nx][ny]=='#'){
                            q.push({nx, ny});
                        }
                    }
                }
            }
        }
    }
    return 0;
};
// Main Function
void solve() {
    cin >> n >> m;
    vis.resize(n, vi(m, 0));
    vector<vector<char>> grid(n,vector<char>(m));
    vector<pii> edges;
    fr(i, n) fr(j, m){
        cin >> grid[i][j];
        if(grid[i][j]=='#')
            edges.pb({i, j});
    }
    if(get(grid))
        print(0);
    for(auto& [x,y]: edges){
        grid[x][y] = '.';
        if(get(grid))
            print(1);
        grid[x][y] = '#';
    }
    fr(i,sz(edges)) rep(j,i+1,sz(edges)-1){
        grid[edges[i].ff][edges[i].ss] = grid[edges[j].ff][edges[j].ss] = '.';
        if(get(grid))
        print(2);
        grid[edges[i].ff][edges[i].ss] = grid[edges[j].ff][edges[j].ss] = '#';
    }
    print(-1);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}