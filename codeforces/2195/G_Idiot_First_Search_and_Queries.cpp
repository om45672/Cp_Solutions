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
struct Tree {
    int n, LOG;
    vector<vector<pair<int,int>>> g;
    vector<int> parent, depth, sz, heavy;
    vector<vector<int>> up;
    vector<int> head, pos, tin, tout;
    vector<long long> distRoot;
    int timer = 0;

    Tree(const vector<vector<int>>& adj, int root = 0) {
        n = adj.size();
        LOG = __lg(n) + 1;
        g.assign(n, {});
        for(int u = 0; u < n; u++)
            for(int v : adj[u])
                g[u].push_back({v, 1});
        init(root);
    }

    void init(int root) {
        parent.assign(n, -1);
        depth.assign(n, 0);
        sz.assign(n, 0);
        heavy.assign(n, -1);
        up.assign(LOG, vector<int>(n));
        head.assign(n, 0);
        pos.assign(n, 0);
        tin.assign(n, 0);
        tout.assign(n, 0);
        distRoot.assign(n, 0);

        vector<int> order;
        vector<int> st = {root};
        parent[root] = -1;
        

        int head_idx = 0;
        vector<int> q = {root};
        while(head_idx < sz(q)){
            int u = q[head_idx++];
            for(auto& edge : g[u]){
                int v = edge.first;
                if(v != parent[u]){
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    q.pb(v);
                }
            }
        }

        for(int u : q) {
            up[0][u] = (parent[u] == -1 ? u : parent[u]);
            for(int i = 1; i < LOG; i++)
                up[i][u] = up[i-1][up[i-1][u]];
        }

        for(int i = sz(q)-1; i >= 0; i--){
            int u = q[i];
            sz[u] = 1;
            for(auto& edge : g[u]){
                int v = edge.first;
                if(v != parent[u]) sz[u] += sz[v];
            }
        }
    }
};
// Main Function
void solve() {
    int n,q; cin>>n>>q;
    vector<vi> adj(n+1);
    vector<pii> child(n+1);
    adj[0].pb(1);
    fr(i,n){
        int l,r; cin>>l>>r;
        child[i+1] = {l,r};
        if(l) adj[i+1].pb(l);
        if(r) adj[i+1].pb(r);
    }
    Tree T(adj,0);
    vi time(n+1),pref(n+1,0);
    vi que; que.pb(0LL);
    time[0]=0,pref[0]=0;
    int curr=0;
    while(curr<sz(que)){
        int node = que[curr++];
        if(node!=0){
            time[node] = 2*T.sz[node]-1;
            pref[node] = pref[T.parent[node]]+time[node];
        }
        for(auto& it: adj[node]){
            if(it==T.parent[node]) continue;
            que.pb(it);
        }
    }
    vi euler,pos(n+1);
    vector<pii> st;
    st.pb({1,0});
    while(!st.empty()){
        int node = st.back().ff;
        int& curr = st.back().ss;
        if(curr==0){
            pos[node] = sz(euler);
            euler.pb(node);
            curr=1;
            if(child[node].ff) st.pb({child[node].ff,0});
        }
        else if(curr==1){
            if(child[node].ff) euler.pb(node);
            curr=2;
            if(child[node].ss) st.pb({child[node].ss,0});
        }
        else{
            if(child[node].ss) euler.pb(node);
            st.pop_back();
        }
    }
    while(q--){
        int node,k; cin>>node>>k;
        int tar = pref[node]-k;
        int u=node;
        for(int i=T.LOG-1;i>=0;--i){
            int par = T.up[i][u];
            if(par!=0 and pref[par]>=tar) u=par;
        }
        int curr_pos = pref[node]-pref[u];
        int rem = k-curr_pos;
        cout<<euler[pos[u]+rem]<<" ";
    }
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}