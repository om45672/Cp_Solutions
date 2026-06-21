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
int n, m, k;
vector<vi> adj;
// Main Function
void solve() {
    cin >> n >> m >> k;
    adj.assign(n + 1, {});
    vi arr;
    fr(i,k){
        int x;
        cin >> x;
        arr.pb(x);
    }
    fr(i,m){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    auto dij = [&](int src, vi &dist) -> void {
        dist[src] = 0;
        priority_queue<pii, vector<pii>, greater<>> pq;
        pq.push({0, src});
        while(!pq.empty()){
            auto [d, node] = pq.top();
            pq.pop();
            if(dist[node]<d)
                continue;
            for(auto& it: adj[node]){
                if(dist[it]>1+d){
                    dist[it] = 1 + d;
                    pq.push({1 + d, it});
                }
            }
        }
    };
    vi d1(n + 1,LINF),dn(n+1,LINF);
    dij(1, d1);
    dij(n, dn);
    sort(all(arr), [&](int i, int j)
         { return d1[i] - dn[i] < d1[j] - dn[j]; });
    int best = d1[arr[0]];
    int ans = -1;
    for (int i = 1; i < sz(arr);++i){
        ans = max(ans, best + dn[arr[i]] + 1);
        best = max(best, d1[arr[i]]);
    }
    print(min(ans,d1[n]));
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}