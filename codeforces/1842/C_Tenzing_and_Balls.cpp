#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n; cin>>n;
    vector<int> dp(n+3),mini(n+3,LLONG_MAX);
    for(int i=1;i<=n;++i){
        int x;
        cin>>x;
        dp[i] = min(dp[i-1]+1,mini[x]);
        mini[x] = min(mini[x],dp[i-1]);
    }
    cout<<n-dp[n]<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}