#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 2002
int p[N],c[N],n,i,a[N];
typedef vector<int>V;
V e[N];

V dfs(int x){
    V v;
    for(auto& it: e[x]){
        V t = dfs(it);
        v.insert(end(v),begin(t),end(t));
    }
    if(c[x]>(int)v.size()){cout<<"NO\n";exit(0);}
    v.insert(begin(v)+c[x],x); 
    return v;
}

void solve(){
    cin>>n; 
    for(int i=1;i<=n;++i){
        cin>>p[i]>>c[i];
        e[p[i]].push_back(i);
    }
    V v = dfs(0);
    for(int i=1;i<=n;++i) a[v[i]] = i;
    cout<<"YES\n";
    for(int i=1;i<=n;++i) cout<<a[i]<<" ";
    cout<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}
