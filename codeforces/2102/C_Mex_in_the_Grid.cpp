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
int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};
// Main Function
void solve() {
    int n; cin>>n;
    vector<vi> ans(n,vi(n,-1));
    int x,y;
    if(n%2==0) x = n/2-1,y=n/2-1;
    else x = n/2,y=n/2;
    ans[x][y] = 0;
    int val = 1,step=1;
    while(val<n*n){
        for(int d=0;d<4;++d){
            int ss = step;
            if(d&1) step++;
            for(int s=0;s<ss and val<n*n;++s){
                x+=dx[d];
                y+=dy[d];
                if(x>=0 and x<n and y>=0 and y<n and ans[x][y]==-1){
                    ans[x][y] = val++;
                }
            }
        }
    }
    fr(i,n){
        fr(j,n) cout<<ans[i][j]<<" ";
        cout<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}