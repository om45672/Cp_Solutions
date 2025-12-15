#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,m;
vector<int> tree;
void solve(){
    cin>>n>>m;
    tree.resize(n);
    unordered_map<int,int> vis;
    queue<pair<int,int>> q;
    for(auto& it: tree){
        cin>>it;
        vis[it] = 1;
        q.push(make_pair(it,0));
    }
    int ans = 0;
    vector<int> print;
    while(!q.empty() and print.size()<m){
        auto [node,depth] = q.front(); q.pop();
        for(auto it: {node-1,node+1}){
            if(vis[it]==1) continue;
            ans+=depth+1;
            print.push_back(it);
            vis[it] = 1;
            if(print.size()==m) break;
            q.push(make_pair(it,depth+1));
        }
    }
    cout<<ans<<endl;
    for(auto& it: print) cout<<it<<" "; cout<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}