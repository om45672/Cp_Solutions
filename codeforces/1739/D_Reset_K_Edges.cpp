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
int n,k;
vector<vi> adj;
int dfs(int node,int par,int lim,int& cnt){
    int maxi = 0;
    for(auto& it: adj[node]){
        if(it==par) continue;
        int h = dfs(it,node,lim,cnt);
        int allowed = (node==0?lim:lim-1);
        if(h+1>allowed)  cnt++;
        else maxi = max(maxi,h+1);
    }
    return maxi;
}
// Main Function
void solve() {
    cin>>n>>k;
    adj.assign(n,{});
    rep(i,2,n){
        int p; cin>>p; --p;
        adj[i-1].pb(p);
        adj[p].pb(i-1);
    }
    int low = 1,high = n;
    auto chk = [&](int mid)->bool{
       int cnt = 0;
       dfs(0,-1,mid,cnt);
       return cnt<=k;
    };
    while(low<=high){
        int mid = (low+high)>>1;
        if(chk(mid)) high = mid-1;
        else low = mid+1;
    }
    print(low);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}