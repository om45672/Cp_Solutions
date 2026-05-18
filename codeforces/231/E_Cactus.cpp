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

struct Tree{
    int n, LOG;
    vector<vi> g;
    vi par, depth;
    vector<vi> up;
    Tree(const vector<vi>& adj,int root=0){
        g = adj;
        n = sz(g);
        LOG = __lg(max(1LL, n)) + 1;
        par.assign(n, -1);
        depth.assign(n, 0);
        up.assign(LOG, vi(n));
        dfs(root, -1);
    }
    void dfs(int u,int p){
        par[u] = p;
        up[0][u] = (p == -1 ? u : p);
        for (int i = 1; i < LOG;++i)
            up[i][u] = up[i - 1][up[i - 1][u]];
        for(auto& v: g[u]){
            if(v==p)
                continue;
            depth[v] = 1 + depth[u];
            dfs(v, u);
        }
    }
    int lca(int a,int b){
        if(depth[a]<depth[b])
            swap(a, b);
        int diff = depth[a] - depth[b];
        fr(i,LOG){
            if(diff&(1LL<<i))
                a = up[i][a];
        }
        if(a==b)
            return a;
        per(i,LOG-1,0){
            if(up[i][a]!=up[i][b]){
                a = up[i][a];
                b = up[i][b];
            }
        }
        return par[a];
    }
};
int power(int b,int e){
    int res = 1;
    while(e){
        if(e&1)
            res = (res * b) % MOD;
        b = (b * b) % MOD;
        e >>= 1;
    }
    return res;
}
vector<vi> g, comp;
vector<pii> edges;
vi id, col, cnt;
vi vis, par, dep;
vi dp;

void dfs(int u,int p){
    vis[u] = 1;
    par[u] = p;
    for(auto& v: g[u]){
        if(v==p)
            continue;
        if(!vis[v]){
            dep[v] = 1 + dep[u];
            dfs(v, u);
            dp[u] += dp[v];
        } else if(dep[v]<dep[u]){
            dp[u]++;
            dp[v]--;
        }
    }
}

void paint(int u,int anc,int cid){
    while(u!=anc){
        id[u] = cid;
        u = par[u];
    }
    id[anc] = cid;
}

void squeez(){
    int n = sz(g);
    vis.assign(n, 0);
    par.assign(n, -1);
    dep.assign(n, 0);
    dp.assign(n, 0);
    id.resize(n);
    iota(all(id), 0);
    dfs(0, -1);
    int nxt = n;
    fr(u,n){
        for(auto& v: g[u]){
            if(v==par[u])
                continue;
            if(dep[v]>=dep[u])
                continue;
            int cid = nxt++;
            paint(u, v, cid);
        }
    }
    vi vals = id;
    sort(all(vals));
    vals.erase(unique(all(vals)), end(vals));
    unordered_map<int, int> mp;
    fr(i, sz(vals)) mp[vals[i]] = i;
    vi nid(n);
    col.assign(sz(vals), 0);
    for(auto& it: vals){
        if(it>=n)
            col[mp[it]] = 1;
    }
    fr(i, n) nid[i] = mp[id[i]];
    id = nid;
}
void get_cnt(Tree& T){
    cnt.assign(T.n, 0);
    queue<int> q;
    q.push(0);
    vi vis(T.n, 0);
    vis[0] = 1;
    cnt[0] = col[0];
    while(!q.empty()){
        auto u = q.front();
        q.pop();
        for(auto& v: T.g[u]){
            if(vis[v])
                continue;
            vis[v] = 1;
            cnt[v] = cnt[u] + col[v];
            q.push(v);
        }
    }
}
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    g.assign(n, {});
    edges.clear();
    fr(i,m){
        int u, v;
        cin >> u >> v;
        --u, --v;
        g[u].pb(v);
        g[v].pb(u);
        edges.pb({u, v});
    }
    squeez();
    comp.assign(sz(col), {});
    for(auto& [u,v]: edges){
        u = id[u], v = id[v];
        if(u==v)
            continue;
        comp[u].pb(v);
        comp[v].pb(u);
    }
    for(auto& vec: comp){
        sort(all(vec));
        vec.erase(unique(all(vec)), end(vec));
    }
    Tree T(comp);
    get_cnt(T);
    int q;
    cin >> q;
    while(q--){
        int u, v;
        cin >> u >> v;
        --u, --v;
        u = id[u], v = id[v];
        int l = T.lca(u, v);
        int cy = cnt[u] + cnt[v] - 2 * cnt[l] + col[l];
        cout << power(2, cy) << '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}