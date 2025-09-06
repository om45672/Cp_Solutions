#include<bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;
#define sz(x) = (int)x.size()
#define F first
#define S second

const int N = 2e5+10;
int dp[2][N],A[2][N],n;
vector<vector<int>> adj;

void DFS(int v, int p=-1){
    dp[0][v] = dp[1][v] = 0;
    for(auto& u: adj[v]){
        if(u==p) continue;
        DFS(u,v);
        dp[0][v] += max(abs(A[0][v]-A[0][u])+dp[0][u],abs(A[0][v]-A[1][u])+dp[1][u]);
        dp[1][v] += max(abs(A[1][v]-A[0][u])+dp[0][u],abs(A[1][v]-A[1][u])+dp[1][u]);
    }
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;++i) cin>>A[0][i]>>A[1][i];
    adj.assign(n+1,{});
    for(int i=1;i<n;++i){
        int u,v; cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    DFS(1);
    cout<<max(dp[0][1],dp[1][1])<<endl;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while(t--) solve();
    return 0;
}