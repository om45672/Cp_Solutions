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
#define mp make_pair
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
int n,m,s,id;
vector<vector<pii>> Adj,revAdj;
vi order,vis,comp;
int calc_sum(int x) {
    if (x <= 0) return 0;
    int lo = 0, hi = 2e9, t = 0;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        __int128 tri = (__int128)mid * (mid + 1) / 2;
        if (tri <= x) {
            t = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    __int128 res =
        (__int128)(t + 1) * x
      - (__int128)t * (t + 1) * (t + 2) / 6;

    return (int)res;
}
void dfs1(int node){
    vis[node] = 1;
    for(auto & [v,w]: Adj[node]) if(!vis[v]) dfs1(v);
    order.pb(node);
}

void dfs2(int node){
    comp[node] = id;
    for(auto& [v,w]: revAdj[node]) if(comp[v]==-1) dfs2(v);
}
vi used;
int get_shroom(int node){
    int ans=0;
    if(used[node]) return 0;
    used[node] = 1;
    for(auto& [v,w]: Adj[node]){
        if(comp[v]==comp[node]){
            ans+=calc_sum(w);
            ans+=get_shroom(v);
        }
    }
    return ans;
}
vi comp_wt;
vi dp;
vector<vector<pii>> dag;
int get_ans(int node){
    if(dp[node] != -1) return dp[node];
    int ans = comp_wt[node];
    for(auto& [v,w]: dag[node]){
        ans = max(ans, comp_wt[node] + w + get_ans(v));
    }
    return dp[node] = ans;
}
// Main Function
void solve() {
    cin>>n>>m;
    Adj.assign(n,{});
    revAdj.assign(n,{});
    fr(i,m){
        int x,y,w; cin>>x>>y>>w;
        --x,--y;
        Adj[x].pb(mp(y,w));
        revAdj[y].pb(mp(x,w));
    }
    cin>>s;
    --s;
    vis.assign(n,0);
    used.assign(n,0);
    order.clear();
    fr(i,n) if(!vis[i]) dfs1(i);
    reverse(all(order));
    comp.assign(n,-1);
    id=0;
    for(auto& it: order){
        if(comp[it]==-1){
            dfs2(it);
            id++;
        }
    }
    comp_wt.assign(id,-1);
    fr(i,n){
        if(comp_wt[comp[i]]==-1){
            comp_wt[comp[i]] = get_shroom(i);
        }
    }   
    dag.assign(id,{});
    fr(u,n){
        for(auto& [v,w]: Adj[u]){
            if(comp[u]!=comp[v]){
                dag[comp[u]].pb(mp(comp[v],w));
            }
        }
    }
    fr(u,id){
        sort(all(dag[u]));
        dag[u].erase(unique(all(dag[u])),dag[u].end());
    }
    dp.assign(id, -1);
    cout<<get_ans(comp[s])<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}