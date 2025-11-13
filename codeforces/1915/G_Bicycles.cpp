#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int LINF = 1e18;

int n,m;
vector<vector<pair<int,int>>> adj;
vector<int> s;

void solve() {
    cin >> n >> m;
    adj.assign(n+1, {});
    
    for(int i=0;i<m;i++){
        int u,v,w; cin >> u >> v >> w;
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }
    
    s.resize(n+1);
    for(int i=1;i<=n;i++) cin >> s[i];
    vector<vector<int>> dist(n+1, vector<int>(1001, LINF));
    dist[1][s[1]] = 0;

    using T = tuple<int,int,int>; 
    priority_queue<T, vector<T>, greater<T>> pq;
    pq.push({0, s[1], 1});

    while(!pq.empty()){
        auto [cost, bike, node] = pq.top();
        pq.pop();
        if(cost != dist[node][bike]) continue;
        int newBike = min(bike, s[node]);
        if(dist[node][newBike] > cost){
            dist[node][newBike] = cost;
            pq.push({cost, newBike, node});
        }
        for(auto &p : adj[node]){
            int nei = p.first;
            int wt = p.second;
            int newCost = cost + wt * bike;
            if(newCost < dist[nei][bike]){
                dist[nei][bike] = newCost;
                pq.push({newCost, bike, nei});
            }
        }
    }

    int ans = LINF;
    for(int b = 1; b <= 1000; b++)
        ans = min(ans, dist[n][b]);
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
    return 0;
}
