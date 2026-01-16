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
vector<string> s;
vector<vi> up,down,l,r;
using T = tuple<int,int,int>;
// Main Function
void solve() {
    cin>>n>>m;
    s.resize(n);
    for(auto& it: s)  cin>>it;
    up.assign(n,vi(m,0));
    down.assign(n,vi(m,0));
    l.assign(n,vi(m,0));
    r.assign(n,vi(m,0));
    fr(i,n) fr(j,m)if (s[i][j] == '*') {
        if (i > 0 && s[i-1][j] == '*')
            up[i][j] = up[i-1][j] + 1;
        if (j > 0 && s[i][j-1] == '*')
            l[i][j] = l[i][j-1] + 1;
    }
    per(i,n-1,0) per(j,m-1,0) if (s[i][j] == '*') {
        if (i+1 < n && s[i+1][j] == '*')
            down[i][j] = down[i+1][j] + 1;
        if (j+1 < m && s[i][j+1] == '*')
            r[i][j] = r[i][j+1] + 1;
    }
    vector<T> ans;
    vector<vi> vis(n,vi(m,0));
    fr(i,n) fr(j,m) if(s[i][j]=='*'){
        int mini = min({up[i][j],down[i][j],l[i][j],r[i][j]});
        if(mini==0) continue;
        vis[i][j] = 1;
        ans.pb({i+1,j+1,mini});
        for(int k=1;k<=mini;++k)
        vis[i][j+k] = vis[i][j-k] = vis[i+k][j] = vis[i-k][j] = 1;
    }
    fr(i,n) fr(j,m) 
    if (s[i][j] == '*' && !vis[i][j]) print(-1);
    cout<<sz(ans)<<endl;
    for(auto& [x,y,len]: ans) cout<<x<<" "<<y<<" "<<len<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}