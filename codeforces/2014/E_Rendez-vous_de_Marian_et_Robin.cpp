#include <bits/stdc++.h>
using namespace std;
#define int long long
const long long INF = (1LL<<60);

int n,m,h;
vector<vector<pair<int,int>>> adj;
vector<int> horse;

vector<long long> dijkstra_full(int src){
    vector<long long> dist(n, INF);
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    dist[src]=0;
    pq.push({0,src});
    while(!pq.empty()){
        auto [d,u]=pq.top(); pq.pop();
        if(d!=dist[u]) continue;
        for(auto &e: adj[u]){
            int v=e.first; int w=e.second;
            if(dist[v] > d + w){
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

struct Best {
    long long d;
    int src;
    Best(){ d = INF; src = -1; }
};

void multisource_half(const vector<long long>& initDist, vector<Best>& best1, vector<Best>& best2){
    using T = tuple<long long,int,int>;
    priority_queue<T, vector<T>, greater<T>> pq;
    for(int a=0;a<n;++a){
        if(horse[a] && initDist[a] < INF){
            pq.push({initDist[a], a, a});
        }
    }

    while(!pq.empty()){
        auto [d,u,src] = pq.top(); pq.pop();
        if(best1[u].src == src || best2[u].src == src) continue;
        if(d < best1[u].d){
            best2[u] = best1[u];
            best1[u].d = d; best1[u].src = src;
        } else if(d < best2[u].d){
            best2[u].d = d; best2[u].src = src;
        } else {
            continue;
        }
        for(auto &e: adj[u]){
            int v = e.first; int w = e.second;
            long long nd = d + (w/2);
            pq.push({nd, v, src});
        }
    }
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t; cin>>t;
    while(t--){
        cin>>n>>m>>h;
        adj.assign(n, {});
        horse.assign(n, 0);
        for(int i=0;i<h;++i){
            int x; cin>>x; --x; horse[x]=1;
        }
        for(int i=0;i<m;++i){
            int u,v,w; cin>>u>>v>>w; --u; --v;
            adj[u].push_back({v,w});
            adj[v].push_back({u,w});
        }
        auto distS = dijkstra_full(0);
        auto distT = dijkstra_full(n-1);
        if(distS[n-1] == INF){
            cout << -1 << "\n";
            continue;
        }
        vector<Best> m1(n), m2(n);
        multisource_half(distS, m1, m2);
        vector<Best> r1(n), r2(n);
        multisource_half(distT, r1, r2);
        long long ans = INF;
        for(int v=0; v<n; ++v){
            if(distS[v] < INF && distT[v] < INF){
                ans = min(ans, max(distS[v], distT[v]));
            }
            if(m1[v].d < INF && distT[v] < INF){
                ans = min(ans, max(m1[v].d, distT[v]));
            }
            if(r1[v].d < INF && distS[v] < INF){
                ans = min(ans, max(distS[v], r1[v].d));
            }
            if(m1[v].d < INF && r1[v].d < INF){
                if(m1[v].src != r1[v].src){
                    ans = min(ans, max(m1[v].d, r1[v].d));
                } else {
                    if(m2[v].d < INF) ans = min(ans, max(m2[v].d, r1[v].d));
                    if(r2[v].d < INF) ans = min(ans, max(m1[v].d, r2[v].d));
                }
            }
        }
        if(ans==INF) cout << -1<<endl;
        else cout << ans<<endl;
    }
    return 0;
}
