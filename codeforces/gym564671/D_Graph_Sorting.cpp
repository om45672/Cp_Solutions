#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

// Aliases
using ll = long long;
using vi = vector<int>;
using pii = pair<int,int>;

// Constants
const int MAXN = 200005;
const int LOG = 20;
const ll LINF = (ll)4e18;

// Globals
struct Edge { int u, v, w; };
int N, M;
vector<pair<int,int>> adj[MAXN];
int parentArr[MAXN][LOG];
ll minEdge[MAXN][LOG];
int depthArr[MAXN];

int findSet(vector<int> &par, int x){
    return par[x] == x ? x : par[x] = findSet(par, par[x]);
}
bool unite(vector<int> &par, int a, int b){
    a = findSet(par,a);
    b = findSet(par,b);
    if(a == b) return false;
    par[b] = a;
    return true;
}

void dfs(int u, int p, ll w){
    parentArr[u][0] = p;
    minEdge[u][0] = (p == -1 ? LINF : w);
    for(auto &pr : adj[u]){
        int v = pr.first;
        int wt = pr.second;
        if(v == p) continue;
        depthArr[v] = depthArr[u] + 1;
        dfs(v, u, wt);
    }
}

void preprocess(int n){
    for(int k = 1; k < LOG; ++k){
        for(int u = 1; u <= n; ++u){
            int mid = parentArr[u][k-1];
            if(mid == -1){
                parentArr[u][k] = -1;
                minEdge[u][k] = LINF;
            } else {
                parentArr[u][k] = parentArr[mid][k-1];
                minEdge[u][k] = min(minEdge[u][k-1], minEdge[mid][k-1]);
            }
        }
    }
}

ll queryMinEdge(int u, int v){
    if(u == v) return LINF; // no edge on path; interpret caller-wise if needed
    if(depthArr[u] < depthArr[v]) swap(u, v);
    ll ans = LINF;
    int diff = depthArr[u] - depthArr[v];
    for(int k = LOG-1; k >= 0; --k){
        if(diff & (1<<k)){
            ans = min(ans, minEdge[u][k]);
            u = parentArr[u][k];
        }
    }
    if(u == v) return ans;
    for(int k = LOG-1; k >= 0; --k){
        if(parentArr[u][k] != parentArr[v][k]){
            ans = min(ans, min(minEdge[u][k], minEdge[v][k]));
            u = parentArr[u][k];
            v = parentArr[v][k];
        }
    }
    // now u and v are children of LCA
    ans = min(ans, min(minEdge[u][0], minEdge[v][0]));
    return ans;
}

void solve(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;
    vi p(N);
    for(auto& it: p) cin>>it;
    vector<Edge> edges(M);
    for(int i = 0; i < M; ++i){
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    // Build Maximum Spanning Tree using Kruskal (sort descending)
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b){
        return a.w > b.w;
    });

    vector<int> par(N+1);
    iota(par.begin(), par.end(), 0);
    int cnt = 0;
    for(auto &e : edges){
        if(unite(par, e.u, e.v)){
            adj[e.u].push_back({e.v, e.w});
            adj[e.v].push_back({e.u, e.w});
            if(++cnt == N-1) break;
        }
    }

    // Initialize parent and minEdge
    for(int i = 1; i <= N; ++i){
        for(int k = 0; k < LOG; ++k){
            parentArr[i][k] = -1;
            minEdge[i][k] = LINF;
        }
        depthArr[i] = 0;
    }

    // run DFS from every unvisited node (in case forest)
    for(int i = 1; i <= N; ++i){
        if(parentArr[i][0] == -1){ // not visited as child
            depthArr[i] = 0;
            dfs(i, -1, LINF);
        }
    }

    preprocess(N);
    int ans = LLONG_MAX;
    for(int i=0;i<N;++i){
        if(p[i]!=(i+1)){
            ans = min(ans,queryMinEdge(p[i],i+1));
        }
    }
    if(ans==LLONG_MAX){
        cout<<-1<<endl;
        return ;
    }
    cout<<ans<<endl;
}

signed main(){
    solve();
    return 0;
}
