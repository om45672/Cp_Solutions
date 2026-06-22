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
vector<set<int>> adj;
set<int> isLeaf;
int ask(int u,int v){
    cout << "? " << u + 1 << " " << v + 1 << endl;
    int w;
    cin >> w;
    assert(w != -1);
    return w - 1;
}
void ans(int r){
    cout << "! " << (r + 1) << endl;
    cout.flush();
    exit(0);
}
void del(int z,int last,int block){
    if(isLeaf.find(z)!=isLeaf.end())
        isLeaf.erase(z);
    for(auto& it: adj[z]){
        if(it==last)
            continue;
        if(it==block)
            adj[it].erase(z);
        else if(adj[it].size()!=0)
            del(it, z, block);
    }
    adj[z].clear();
}
// Main Function
void solve() {
    cin >> n;
    adj.resize(n);
    rep(i,1,n-1){
        int u, v;
        cin >> u >> v;
        --u, --v;
        adj[u].insert(v);
        adj[v].insert(u);
    }
    fr(i,n){
        if(sz(adj[i])==1)
            isLeaf.insert(i);
    }
    while(isLeaf.size()>1){
        int u = *isLeaf.begin();
        isLeaf.erase(u);
        int v = *isLeaf.begin();
        isLeaf.erase(v);
        int w = ask(u, v);
        if(w==u or w==v)
            ans(w);
        del(u, -1, w);
        del(v, -1, w);
        if(adj[w].size()<=1)
            isLeaf.insert(w);
    }
    ans(*isLeaf.begin());
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}