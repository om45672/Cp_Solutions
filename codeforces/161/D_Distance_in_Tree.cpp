#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5+5;
vector<int> adj[N];
bool blocked[N];
int sub[N],n,k;
int ans =0;

void get_size(int node,int par){
    sub[node] = 1;
    for(auto& it: adj[node]){
        if(it == par or blocked[it]) continue;
        get_size(it,node);
        sub[node]+=sub[it];
    }
}

int centroid(int node,int par,int n){
    for(auto& it: adj[node]){
        if(it == par or blocked[it]) continue;
        if(sub[it]>n/2) return centroid(it,node,n);
    }
    return node;
}

void get_depth(int node,int par,int depth,vector<int>& depths){
    if(depth>k) return ;
    depths.push_back(depth);
    for(auto& it: adj[node]){
        if(it == par or blocked[it]) continue;
        get_depth(it,node,depth+1,depths);
    }
}

void decompose(int node){
    get_size(node,-1);
    int cent = centroid(node,-1,sub[node]);
    blocked[cent] = 1;
    vector<int> cnt(k+1,0);
    cnt[0] = 1;
    for(auto& it: adj[cent]){
        if(blocked[it]) continue;
        vector<int> depths;
        get_depth(it,cent,1,depths);
        for(auto& d: depths){
            if(d<=k) ans+=cnt[k-d];
        }
        for(auto& d: depths){
            if(d<=k) cnt[d]++;
        }
    }
    for(auto& it: adj[cent]) if(!blocked[it])
        decompose(it);
}


signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>k;
    for(int i=1;i<n;++i){
        int a,b; cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    decompose(1);
    cout<<ans<<endl;
}