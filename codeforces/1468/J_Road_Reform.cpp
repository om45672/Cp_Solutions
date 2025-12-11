#include<bits/stdc++.h>
using namespace std;
#define int long long
const int INF = (int)1e18;
struct DSU{
    vector<int> par;
    DSU(int n){
        par.resize(n+1);
        iota(begin(par),end(par),0);
    }
    inline int find(int x){
        return x==par[x]?x:par[x] = find(par[x]);
    }
    inline bool merge(int u,int v){
        u =find(u);
        v = find(v);
        if(u!=v){
            par[u] = v;
            return true;
        }
        return false;
    }
};

void solve(){
    int n,m,k; cin>>n>>m>>k;
    using T = tuple<int,int,int>;
    vector<T> edges(m);
    for(auto& [s,u,v]: edges) cin>>u>>v>>s;
    sort(begin(edges),end(edges));
    DSU dsu(n);
    int ans =0;
    for(auto& [s,u,v]: edges){
        if(dsu.merge(u,v)){
            ans+=max(s-k,0LL);
        }
    }
    if(ans==0){
        ans = INF;
        for(auto& [s,u,v]: edges){
            ans = min(ans,llabs(s-k));
        }
    }
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}