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

// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    
    // CHANGED: Replaced unordered_set with a standard vector of vectors
    vector<vi> adj(n+1);
    fr(i,m){
        int u, v;
        cin >> u >> v;
        // CHANGED: Use pb instead of insert
        adj[u].pb(v);
        adj[v].pb(u);
    }
    
    // ADDED: Sort each adjacency list once to enable fast binary search
    rep(i, 1, n) sort(all(adj[i]));
    
    set<int> rm;
    rep(i, 1, n) rm.insert(i);
    vector<vi> ans;
    queue<int> q;
    while(!rm.empty()){
        int s = *rm.begin();
        rm.erase(s);
        ans.pb({});
        auto &curr = ans.back();
        q.push(s);
        while(!q.empty()){
            int u = q.front();
            q.pop();
            curr.pb(u);
            vi take;
            auto it = rm.begin();
            while(it!=rm.end()){
                int v = *it;
                if(binary_search(all(adj[u]), v))
                    ++it;
                else{
                    take.pb(v);
                    it = rm.erase(it);
                }
            }
            for(int v: take)
                q.push(v);
        }
    }
    
    cout << ans.size() << '\n';
    for(auto& it: ans){
        cout << sz(it) << " ";
        for(auto& i: it)
            cout << i << " ";
        cout << '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}