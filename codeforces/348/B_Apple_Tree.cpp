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
#define i2 __int128
// Global
const int MAXN = 1e5+45;
vi adj[MAXN];
int val[MAXN],step[MAXN],total[MAXN];
int n;
int ans;
void dfs(int node=1,int par=0){
    int ccnt = 0;
    int mini = LINF;
    int lc = 1;
    int wt = 0;
    for(auto& it: adj[node]){
        if(it==par) continue;
        ccnt++;
        dfs(it,node);
        mini = min(mini,total[it]);
        int g = gcd(lc,step[it]);
        i2 tmp = (i2)(lc/g)*step[it];
        if(tmp>LINF) tmp = LINF;
        lc = tmp;
    }
    if(!ccnt){
        total[node] = val[node];
        step[node] = 1;
        return ;
    }
    int base = (mini/lc)*lc;
    total[node] = base*ccnt;
    i2 nxt = (i2)lc*ccnt;
    if(nxt>LINF) nxt=LINF;
    step[node] = (int)nxt;
};
// Main Function
void solve() {
    cin>>n;
    ans = 0;
    rep(i,1,n) cin>>val[i],ans+=val[i];
    fr(i,n-1){
        int u,v; cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs();
    print(ans-total[1]);    
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}