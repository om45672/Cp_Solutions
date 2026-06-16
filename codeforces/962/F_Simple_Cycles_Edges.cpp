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
int n, m;
vector<vector<pii>> adj;
vector<pii> edges;
vi tin, low;
int timer = 0;
stack<int> st;
vi ans;

void dfs(int node,int p){
    tin[node] = low[node] = ++timer;
    for(auto& [nei,id]: adj[node]){
        if(id==p)
            continue;
        if(!tin[nei]){
            st.push(id);
            dfs(nei, id);
            low[node] = min(low[node], low[nei]);
            if(low[nei]>=tin[node]){
                vi edge;
                set<int> vert;
                while(1){
                    int eid = st.top();
                    st.pop();
                    edge.pb(eid);
                    vert.insert(edges[eid].ff);
                    vert.insert(edges[eid].ss);
                    if(eid==id)
                        break;
                }
                if(sz(edge)==sz(vert)){
                    for(auto& eid: edge)
                        ans.pb(eid);
                }
            }
        } else if(tin[nei]<tin[node]){
            st.push(id);
            low[node] = min(low[node], tin[nei]);
        }
    }
}

// Main Function
void solve() {
    cin >> n >> m;
    adj.assign(n + 1, {});
    edges.resize(m + 1);
    rep(i,1,m){
        int u, v;
        cin >> u >> v;
        edges[i] = {u, v};
        adj[u].pb({v,i});
        adj[v].pb({u,i});
    }
    tin.assign(n + 1, 0);
    low.assign(n + 1, 0);
    rep(i, 1, n) if (!tin[i]) dfs(i, -1);
    sort(all(ans));
    cout << sz(ans) << '\n';
    fr(i, sz(ans)) cout << ans[i] << " \n"[i + 1 == sz(ans)];
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}