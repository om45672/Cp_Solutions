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
int n,m;
string hori,vert;
int vis[21][21];
pii get_dxn(char ch){
    if(ch=='>') return {0,1};
    else if(ch=='<') return {0,-1};
    else if(ch=='^') return {-1,0};
    return {1,0};
}
void dfs(int x=0,int y=0){
    vis[x][y] = 1;
    for(auto [dx,dy]: {get_dxn(hori[x]),get_dxn(vert[y])}){
        int nx = x+dx;
        int ny = y+dy;
        if(nx>=0 and nx<n and ny>=0 and ny<m and !vis[nx][ny]) dfs(nx,ny);
    }
}

// Main Function
void solve() {
    cin>>n>>m;
    cin>>hori>>vert;
    memset(vis,0,sizeof vis);
    fr(i,n) fr(j,m){
        memset(vis,0,sizeof vis);
        dfs(i,j);
        fr(x,n) fr(y,m) if(!vis[x][y]) print("NO");
    }
    yes;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}