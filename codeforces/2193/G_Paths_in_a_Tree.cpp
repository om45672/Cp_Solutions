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
vector<vi> adj;
vi len;
int ask(int a,int b){
    cout<<"? "<<a<<" "<<b<<endl;
    int res; cin>>res; return res;
}
void dfs(int node = 0,int par = -1){
    len.pb(node+1);
    for(auto& it: adj[node]){
        if(it==par)  continue;
        dfs(it,node);
    }
}
// Main Function
void solve() {
    cin>>n;
    adj.assign(n,{});
    len.clear();
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs();
    for(int i=0;i<sz(len)-1;i+=2){
        if(ask(len[i],len[i+1])){
            if(ask(len[i],len[i])) cout<<"! "<<len[i]<<endl;
            else cout<<"! "<<len[i+1]<<endl;
            return ;
        }
    }
    cout<<"! "<<len.back()<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}