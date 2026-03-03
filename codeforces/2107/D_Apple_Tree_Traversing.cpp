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

// Main Function
void solve() {
    int n;
    cin >> n;
    vector<vi> adj(n + 1);
    fr(i,n-1){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    vector<bool> used(n + 1, false), seen(n + 1, false);
    vector<array<int, 3>> ans;
    vi p(n + 1, -1);
    while(1){
        if(count(used.begin()+1,used.end(),false)==0)
            break;
        seen.assign(n + 1, false);
        auto dfs = [&](auto &&dfs, int u, int par) -> pii{
            pii ans = {1, u};
            p[u] = par;
            seen[u] = 1;
            for(auto& v: adj[u]){
                if(v==par or used[v])
                    continue;
                auto pi = dfs(dfs, v, u);
                pi.ff += 1;
                ans = max(ans, pi);
            }
            return ans;
        };
        rep(i,1,n) if(!used[i] and !seen[i]){
            auto [d1, j] = dfs(dfs, i, -1);
            auto [d2, k] = dfs(dfs, j, -1);
            ans.pb({d2, max(j, k), min(j, k)});
            while(k!=-1){
                used[k] = 1;
                k = p[k];
            }
        }
    }
    sort(rall(ans));
    for(auto& [x,y,z]: ans)
        cout << x << " " << y << " " << z <<" ";
    cout << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}