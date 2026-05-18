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
/*
    obs:
        <=> it's approx. a tournament graph(semi complete directed)
        <=> so ans is just the hamiltonian path of inverse graph
        <=> in a semicomplete tournament graph reverse(dfs+topo) = valid hamiltonian always (ans is never -1)
*/
// Main Function
void solve() {
    int n,m;
    cin >> n >> m;
    vector<vi> adj(n);
    set<int> rm;
    queue<int> q;
    fr(i,m){
        int u, v;
        cin >> u >> v;
        --u, --v;
        adj[u].pb(v);
    }
    for(auto& it: adj)
        sort(all(it));
    vi ans;
    fr(i, n)  rm.insert(i);
    auto dfs = [&](this auto&& dfs,int u)->void{
        rm.erase(u);
        int v = -1;
        while(1){
            auto it = rm.upper_bound(v);
            if(it==rm.end())
                break;
            v = *it;
            if(!binary_search(all(adj[u]),v))
                dfs(v);
        }
        ans.pb(u);
    };
    fr(i,n){
        if(rm.count(i))
            dfs(i);
    }
    reverse(all(ans));
    for(auto& it: ans) cout<<it+1<<" ";
    cout << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}