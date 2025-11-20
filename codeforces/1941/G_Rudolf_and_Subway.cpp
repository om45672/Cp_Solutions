#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

struct Edge {
    int to, w;
};

int n, m;
vector<tuple<int,int,int>> edges;

// Map (node,color) → virtual ID
unordered_map<long long,int> id;
int getID(int node, int color){
    long long key = ((long long)node << 32) | (unsigned long long)color;
    if(id.count(key)) return id[key];
    int new_id = id.size();
    id[key] = new_id;
    return new_id;
}

void solve(){
    cin >> n >> m;
    edges.clear();
    edges.reserve(m);
    id.clear();

    for(int i=0;i<m;i++){
        int u,v,c;
        cin >> u >> v >> c;
        edges.emplace_back(u,v,c);
    }

    int b,e;
    cin >> b >> e;

    int base = n + 5; // virtual nodes start here

    // Build graph
    vector<vector<Edge>> g(n + 5 + 2*m);

    for(auto &[u,v,c] : edges){
        int A = base + getID(u, c);
        int B = base + getID(v, c);

        // Entering a line costs 1
        g[u].push_back({A, 1});
        g[v].push_back({B, 1});

        // Exiting line costs 0
        g[A].push_back({u, 0});
        g[B].push_back({v, 0});

        // Traveling along same line costs 0
        g[A].push_back({B, 0});
        g[B].push_back({A, 0});
    }

    int N = g.size();
    const int INF = 1e18;
    vector<int> dist(N, INF);

    deque<int> dq;
    dq.push_back(b);
    dist[b] = 0;

    while(!dq.empty()){
        int u = dq.front(); dq.pop_front();
        int du = dist[u];

        for(auto &e : g[u]){
            int v = e.to;
            int w = e.w;
            if(du + w < dist[v]){
                dist[v] = du + w;
                if(w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }

    cout << dist[e] << "\n";
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while(t--) solve();
}
