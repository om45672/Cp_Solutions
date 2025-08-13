#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9+7;
int power(int base, int exp){
    int res = 1;
    while(exp){
        if(exp&1) res = res*base%MOD;
        base = base*base%MOD;
        exp>>=1;
    }
    return res;
}

struct Dsu{
    vector<int> par,size;
    Dsu(int n){
        par.resize(n+1);
        size.assign(n+1,1);
        for(int i=1;i<=n;++i) par[i] = i;
    }
    int find(int x){
        if(par[x]==x) return x;
        return par[x] = find(par[x]);
    }
    void merge(int u, int v){
        u = find(u); v = find(v);
        if(u!=v){
            if(size[u]<size[v]) swap(u,v);
            par[v] = u;
            size[u]+=size[v];
        }
    }
    int sz(int u){
        return size[u];
    }
};

signed main(){
    int n,k; cin>>n>>k;
    Dsu ds(n);
    for(int i=1;i<n;++i){
        int u,v,x; cin>>u>>v>>x;
        if(x==0) ds.merge(u,v);
    }
    set<int> par;
    int total = power(n,k);
    int bad = 0;
    for(int u = 1;u<=n;++u){
        int p = ds.find(u);
        if(!par.count(p)){
            par.insert(p);
            bad = (bad+power(ds.sz(p),k))%MOD;
        }
    }
    cout<<(total-bad+MOD)%MOD<<endl;
    return 0;
}