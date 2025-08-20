#include<bits/stdc++.h>
using namespace std;

struct DSU{
    vector<int> par,size;
    DSU(int n){
        par.resize(n+1);
        size.assign(n+1,1);
        iota(begin(par),end(par),0);
    }
    int find(int x){
        if(par[x]==x) return x;
        return par[x] = find(par[x]);
    }
    void merge(int u, int v){
        u = find(u),v = find(v);
        if(u!=v){
            if(size[u]<size[v]) swap(u,v);
            par[v] = u;
            size[u]+=size[v];
        }
    }
    int get_size(int x){
        return size[find(x)];
    }
};
int n;
vector<int> a;
void solve(){
    cin>>n;
    a.resize(n+1);
    DSU dsu(n);
    int indicnt = 0,szindi = 0;
    for(int i=1;i<=n;++i){
        cin>>a[i];
        int u =i;
        int v = a[i];
        if(dsu.find(u)!=dsu.find(v)){
            dsu.merge(u,v);
        }
        else{
            if(a[u]==v and a[v]==u) continue; 
            else{
                indicnt++;
                szindi+=dsu.get_size(v);
            }// circle greater than 2 and they are already in same group than the cicle is completed we can't add more to it;
        }
    }
    if(szindi==n){ // if all individual circles sum up to n elements then min will we indicnt else the remaining will form one more so add 1 more to the answer
        cout<<indicnt<<" ";
    }
    else{
        cout<<indicnt+1<<" ";
    }
    int maxi =0;
    for(int i=1;i<=n;++i){
        if(dsu.find(i)==i) maxi++;
    }
    cout<<maxi<<endl;
}

signed main(){
    int t; cin>>t;
    while(t--) solve();
    return 0;
}