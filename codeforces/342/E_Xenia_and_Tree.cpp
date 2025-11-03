#include<bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e18;
const int LOG = 19;
const int N = 1e5+5;
vector<vector<int>> adj;
vector<int> lvl,depth,sz,cpar,dstRed;
int jmp[LOG][N];

int get_size(int node,int par){
    sz[node] =1;
    for(auto& it: adj[node]){
        if(it == par or lvl[it]) continue;
        sz[node]+=get_size(it,node);
    }
    return sz[node];
}

void get_depth(int node,int par){
    jmp[0][node] = par;
    for(auto& it: adj[node]){
        if(it==par) continue;
        depth[it] = 1+depth[node];
        get_depth(it,node);
    }
}

int lca(int u,int v){
    if(depth[u]<depth[v]) swap(u,v);
    int diff = depth[u]-depth[v];
    for(int i=LOG-1;i>=0;--i) if((diff>>i)&1) u = jmp[i][u];
    if(u==v) return u;
    for(int i=LOG-1;i>=0;--i){
        if(jmp[i][u]!=jmp[i][v]){
            u = jmp[i][u];
            v = jmp[i][v];
        }
    }
    return jmp[0][u];
}

int centroid(int node,int par,int n){
    for(auto& it: adj[node]){
        if(it!=par and !lvl[it] and sz[it]>n/2) return centroid(it,node,n);
    }
    return node;
}

int decomp(int i,int l){
    int cent = centroid(i,-1,get_size(i,-1));
    lvl[cent] = l;
    cpar[cent] = 0;
    for(auto& it: adj[cent]) if(!lvl[it])
        cpar[decomp(it,l+1)] = cent;
    return cent;
}

inline int dist(int u,int v){
    return depth[u]+depth[v]-2*depth[lca(u,v)];
}

void paintRed(int u){
    int v = u;
    while(v){
        dstRed[v] = min(dstRed[v],dist(u,v));
        v  = cpar[v];
    }
}

int distRed(int u){
    int ans =INF,v=u;
    while(v){
        ans = min(ans,dstRed[v]+dist(u,v));
        v = cpar[v];
    }
    return ans;
}

void solve(){
    int n,m; cin>>n>>m;
    adj.assign(n+1,{});
    lvl.assign(n+1,0);
    depth.assign(n+1,0);
    cpar.assign(n+1,-1);
    sz.assign(n+1,0);
    dstRed.assign(n+1,INF);
    memset(jmp,-1,sizeof(jmp));
    for(int i=1;i<n;++i){
        int u,v; cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    get_size(1,-1);
    get_depth(1,-1);
    for(int j=0;j<LOG-1;++j){
        for(int i=1;i<=n;++i){
            if(jmp[j][i]!=-1)
                jmp[j+1][i] = jmp[j][jmp[j][i]];
            else   
                jmp[j+1][i] = -1;
        }
    }
    centroid(1,-1,n);
    decomp(1,1);
    paintRed(1);
    while(m--){
        int t; cin>>t;
        int v; cin>>v;
        if(t==1) paintRed(v);
        else cout<<distRed(v)<<endl;
    }
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}