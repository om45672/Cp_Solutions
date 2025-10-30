#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;

inline int add(int x,int y){
    x+=y;
    if(x>=mod) x-=mod;
    if(x<0) x+=mod;
    return x;
}

void solve(){
    int n; cin>>n;
    vector<int> par(n),dep(n);
    vector<vector<int>> adj(n);
    for(int i=1;i<n;++i){
        cin>>par[i];
        --par[i];
        dep[i] = 1+dep[par[i]];
        adj[dep[i]].push_back(i);
    }
    vector<int> dp(n),tot(n);
    dp[0] = tot[0] = 1;
    for(int i=1;i<n;++i){
        for(auto& it: adj[i]){
            dp[it] = add(tot[dep[it]-1],dep[it]==1?0:-dp[par[it]]);
            tot[dep[it]] = add(tot[dep[it]],dp[it]);
        }
    }
    int ans =0;
    for(int i=0;i<n;++i){
        ans = add(ans,dp[i]);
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