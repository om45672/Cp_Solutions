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
    int n, a, b, da, db;
    cin >> n >> a >> b >> da >> db;
    vector<vi> adj(n+1);
    fr(i,n-1){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    auto bfs = [&](int src)->pair<int,vi>{
        vi dist(n+1,INF);
        dist[src] = dist[0] = 0;
        queue<int> q;
        q.push(src);
        while(!q.empty()){
            auto node = q.front();
            q.pop();
            for(auto& nei: adj[node]){
                if(dist[nei]==INF){
                    dist[nei] = 1 + dist[node];
                    q.push(nei);
                }
            }
        }
        int maxi = *max_element(all(dist));
        int maxiid = -1;
        rep(i,1,n) if(maxi==dist[i]){
            maxiid = i;
            break;
        }
        return {maxiid, dist};
    };
    auto [max_node, dista] = bfs(a);
    int dist_ab = dista[b];
    auto [other_max, other_dist] = bfs(max_node);
    int dia = other_dist[other_max];
    if(dist_ab<=da)
        print("Alice");
    else if(2*da>=dia)
        print("Alice");
    else if(db>2*da)
        print("Bob");
    else
        print("Alice");
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}