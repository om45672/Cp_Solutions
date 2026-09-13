#include <bits/stdc++.h>
#include<iostream>
using namespace std;
#define int long long
void dis(int node,int parent,vector<vector<int>>&adj,vector<int>&cost){
   if(parent != -1) cost[node] = cost[parent] + cost[node];
    for(auto child : adj[node]) if(child != parent) dis(child,node,adj,cost);
}
void compare(int node,int parent ,int parent_files,vector<vector<int>>&adj,vector<int>&cost,vector<int>&files,vector<int>&final_value){
    int totalfiles = parent_files + files[node];
    for(auto child : adj[node]){
        if(child != parent){
            final_value[child] = final_value[node] + (totalfiles - files[child]) - (files[child])*(cost[child] - cost[node]);
            compare(child,node,totalfiles - files[child],adj,cost,files,final_value);
        }
    }
}
void filematchup(int node,int parent,vector<vector<int>>&adj,vector<int>&files){
    for(auto child : adj[node]) if(child != parent) filematchup(child,node,adj,files);
    for(auto child : adj[node]) if(child != parent) files[node] += files[child];
}
void solve() {
    int n; cin >>n;
    vector<vector<int>>adj(n+5);
    vector<int> cost(n+5),files(n+5);
    for(int i=2;i<=n;i++){
        int parent,c; cin >>parent>>c;
        adj[i].push_back(parent);
        adj[parent].push_back(i);
       cost[i]=c;
    }
    for(int i=1;i<=n;i++) cin >>files[i];
    vector<int>final_value(n+5);
     dis(1,-1,adj,cost);
    for(int i =2;i<=n;i++) final_value[1] += cost[i]*files[i];
    filematchup(1,-1,adj,files);
    compare(1,-1,0,adj,cost,files,final_value);
    int mini = LLONG_MAX;
    for(int i=1;i<=n;i++) mini = min(mini,final_value[i]);
    cout <<mini<<endl;
    for(int i=1;i<=n;i++) if(final_value[i]==mini) cout <<i<<" ";
    cout <<endl;
   

}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T=1;
    while (T--) {
        solve();
    }
    return 0;
}