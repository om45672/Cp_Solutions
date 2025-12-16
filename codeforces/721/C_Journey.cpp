#include<bits/stdc++.h>
using namespace std;
const int INF = 1e9+4;
int n,m,t;
vector<vector<pair<int,int>>> adj;

void solve(){
    cin>>n>>m>>t;
    adj.assign(n,{});
    for(int i=0;i<m;++i){
        int u,v,w; cin>>u>>v>>w;
        --u,--v;
        adj[u].push_back(make_pair(v,w));
    }
    using T = tuple<int,int,int>;
    priority_queue<T,vector<T>,greater<T>> pq;
    pq.push(make_tuple(0,0,1)); 
    vector<vector<int>> cost(n,vector<int>(n+1,INF));
    vector<vector<int>> par(n,vector<int>(n+1,-1));
    cost[0][1] =  0; 
    int maxi = 1;
    while(!pq.empty()){
        auto [time,node,vis] = pq.top(); pq.pop();
        if(time>t) break;
        if(node==n-1) maxi = max(maxi,vis);
        if(time>cost[node][vis]) continue;
        for(auto& [nei,wt]: adj[node]){
            int newtime = time+wt;
            int newvis = 1+vis;
            if(cost[nei][newvis]>newtime){
                cost[nei][newvis] = newtime;
                par[nei][newvis] = node;
                pq.push(make_tuple(newtime,nei,newvis));
            }
        }
    }
    cout<<maxi<<endl;
    vector<int> path;
    int curr = n-1,vis = maxi;
    while(curr!=-1){
        path.push_back(curr);
        curr = par[curr][vis--];
    }
    reverse(begin(path),end(path));
    for(auto& it: path) cout<<it+1<<" \n"[it==n-1];
}   

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}