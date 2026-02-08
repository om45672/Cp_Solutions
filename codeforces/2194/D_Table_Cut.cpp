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
    int n,m; cin>>n>>m;
    vector<vi> a(n,vi(m)),hori(n,vi(m+1,0));
    int total =0;
    fr(i,n) fr(j,m){
        cin>>a[i][j];
        total+=a[i][j]==1;
    }
    fr(i,n) fr(j,m){
        hori[i][j+1] = hori[i][j]+a[i][j];
    }
    vector<vector<pii>> dp(n+1,vector<pii>(m+1)); // mn,mx
    dp[n][m] = {0,0};
    per(i,n,0) per(j,m,0){
        if(i==n and j==m) continue;
        int mini = LINF,maxi=-LINF;
        if(j+1<=m){
            mini = min(mini,dp[i][j+1].ff);
            maxi = max(maxi,dp[i][j+1].ss);
        }
        if(i+1<=n){
            mini = min(mini,hori[i][j]+dp[i+1][j].ff);
            maxi = max(maxi,hori[i][j]+dp[i+1][j].ss);
        }
        dp[i][j] = {mini,maxi};
    }
    int tar = total/2;
    int ans = tar*(total-tar);
    cout<<ans<<endl;
    string res = "";
    int cx=0,cy=0;
    int val =0;
    while(cx<n or cy<m){
        bool found = 0;
        if(cy+1<=m){
            int need = tar-val;
            if(need>=dp[cx][cy+1].ff and need<=dp[cx][cy+1].ss){
                res+='R';
                cy++;
                found = 1;
            }
        }
        if(!found){
            res+='D';
            val+=hori[cx][cy];
            cx++;
        }
    }
    print(res);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}