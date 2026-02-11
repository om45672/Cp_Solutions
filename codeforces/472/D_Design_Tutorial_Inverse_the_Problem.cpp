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
int n;
vector<vi> dist;
// Main Function
void solve() {
    cin>>n;
    dist.resize(n,vi(n));\
    set<int> present;
    fr(i,n) fr(j,n){
        cin>>dist[i][j];
        if(!i) present.insert(dist[i][j]);
    }
    fr(i,n) fr(j,n){
        if(dist[i][j]!=dist[j][i]){
            no;
            return ;
        }
        if(i!=j and !dist[i][j]){
            no;
            return ;
        } 
        if(i==j and dist[i][j]){
            no;
            return ;
        }
    }
    rep(i,1,n-1) rep(j,i+1,n-1){
        int apb = dist[0][i],apc=dist[0][j];
        int bpc = dist[i][j];
        int twox = apb+apc-bpc;
        if(twox&1){
            no;
            return ;
        }
        twox/=2;
        if(!present.count(twox)){
            no;
            return ;
        }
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