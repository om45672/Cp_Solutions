#include<bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e18;
int n;
vector<int> par,sum;
vector<vector<int>> adj;

void dfs(int node =0,int par =0){
    int mini = INF;
    for(auto& it: adj[node]){
        mini = min(mini,sum[it]);
    }
    if(sum[node]==-1)
    sum[node] = mini==INF?sum[par]:mini;
    for(auto& it: adj[node]) dfs(it,node);
}

void solve(){
    cin>>n;
    par.resize(n),sum.resize(n);
    par[0] = -1;
    adj.assign(n,{});
    for(int i=1;i<n;++i){
        cin>>par[i];
        --par[i];
        adj[par[i]].push_back(i);
    }
    for(int i=0;i<n;++i) cin>>sum[i];
    dfs();
    // for(auto& it: sum) cerr<<it<<" "; cerr<<endl;
    int ans = sum[0];
    for(int i=1;i<n;++i){
       ans+=sum[i]-sum[par[i]];
        if(sum[i]-sum[par[i]]<0){
            cout<<-1<<endl;
            return ;
        }
    }
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}