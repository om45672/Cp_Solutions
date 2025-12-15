#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n,m; cin>>n>>m;
    string a,b; cin>>a>>b;
    vector<vector<int>> dp(n+1,vector<int>(m+1,0));
    int maxi = 0;
    for(int i=n-1;i>=0;--i){
        for(int j=m-1;j>=0;--j){
            if(a[i]==b[j]) dp[i][j] = max(dp[i][j],dp[i+1][j+1]+2);
            else dp[i][j] = max({0LL,dp[i+1][j]-1,dp[i][j+1]-1});
            maxi = max(maxi,dp[i][j]);
        }
    }
    cout<<maxi<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}