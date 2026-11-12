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
#define vf views::filter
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
int n;
vi a,b;
vector<vi> adj;
const int N = 2e5+5;
set<int> vals[N];
void init(int node=0,int par=-1){
    b[node] = a[node];
    if(par!=-1) b[node]^=b[par];
    for(auto& it: adj[node]) if(it!=par)
    init(it,node);
}

int ans =0;

void calc(int node=0,int par=-1){
    bool bad = false;
    vals[node].insert(b[node]);
    for(auto& nei: adj[node]) if(nei!=par){
        calc(nei,node);
        if(sz(vals[node])<sz(vals[nei])) vals[node].swap(vals[nei]);
        for(auto& it: vals[nei]) bad |= vals[node].count(it^a[node]);
        for(auto& it: vals[nei]) vals[node].insert(it);
        vals[nei].clear();
    }
    if(bad){
        ++ans;
        vals[node].clear();
    }
}

// Main Function
void solve() {
    cin>>n;
    a.resize(n); fr(i,n) cin>>a[i];
    b.resize(n);
    adj.assign(n,{});
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    init();
    calc();
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}