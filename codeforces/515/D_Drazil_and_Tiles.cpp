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
#define no cout << "Not unique\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
int n, m;
// lrud
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int ch[4] = {'^', 'v', '<', '>'};
vector<vector<char>> grid;
// Main Function
void solve() {
    cin >> n >> m;
    grid.resize(n, vector<char>(m));
    fr(i, n) fr(j, m) cin >> grid[i][j];
    vector<vi> indeg(n, vi(m, 0));
    auto ans = grid;
    queue<pii> q;
    fr(i,n) fr(j,m){
        int dot = 0;
        fr(k,4){
            int nx = i + dx[k];
            int ny = j + dy[k];
            if(nx>=0 and nx<n and ny>=0 and ny<m and grid[nx][ny]=='.')
                dot++;
        }
        indeg[i][j] = dot;
        if(indeg[i][j]==1)
            q.push({i, j});
    }
    auto relax = [&](int x, int y) -> void {
        fr(i,4){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx>=0 and nx<n and ny>=0 and ny<m and grid[nx][ny]=='.'){
                indeg[nx][ny]--;
                if(indeg[nx][ny]==1)
                    q.push({nx, ny});
            }
        }
    };
    while(!q.empty()){
        auto [x, y] = q.front();
        q.pop();
        if(ans[x][y]!='.')
            continue;
        fr(i,4){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx>=0 and nx<n and ny>=0 and ny<m and ans[nx][ny]=='.'){
                relax(nx, ny);
                ans[nx][ny] = ch[i];
                if(i&1)
                    ans[x][y] = ch[i - 1];
                else
                    ans[x][y] = ch[i + 1];
                break;
            }
        }
    }
    fr(i,n) fr(j,m){
        if(ans[i][j]=='.'){
            no;
            return;
        }
    }
    fr(i,n){
        fr(j,m){
            cout << ans[i][j];
        }
        cout << endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}