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
int n, k, v;
vector<vi> adj;
vi s;

void dfs(int node,int par){
    vi child;
    bool isLeaf = 1;
    for(auto& it: adj[node]){
        if(it==par)
            continue;
        isLeaf = 0;
        dfs(it, node);
        child.pb(s[it]);
    }
    if(isLeaf){
        s[node] = -LINF;
        return;
    }
    nth_element(begin(child), begin(child) + 1, end(child));
    if(sz(child)==1){
        s[node] = max(child[0] + 1, 0LL);
    }
    else{
        if(child[1]>=k-1 or child[0]+child[1]+2>=k)
            s[node] = max(child[0]+1,0LL);
        else
            s[node] = -LINF;
    }
}

// Main Function
void solve() {
    cin >> n >> k >> v;
    --v;
    adj.assign(n, {});
    s.assign(n, -LINF);
    fr(i,n-1){
        int u, v;
        cin >> u >> v;
        --u, --v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs(v, -1);
    if(s[v]<0)
        yes;
    else
        no;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout.tie(0);
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}