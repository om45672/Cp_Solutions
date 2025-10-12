#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 17;
int n; 
const int MASK = (1<<16)+20;
string g[N],w[N];
int dp[MASK][N];
bool mat[N][N];

void solve(){
    cin>>n;
    for(int i=0;i<n;++i) cin>>g[i]>>w[i];
    for(int i=0;i<n;++i){
        for(int j=0;j<n;++j){
            mat[i][j] = (g[i]==g[j] || w[i]==w[j]);
        }
    }
    for(int mask = 0;mask<(1<<n);++mask){
        for(int i=0;i<n;++i) dp[mask][i] = 0;
    }
    for(int i=0;i<n;++i) dp[(1<<i)][i] = 1;
    int ans =0;

    for(int mask = 1;mask<(1<<n);++mask){
        for(int i=0;i<n;++i){
            if(!(mask&(1<<i))) continue;
            for(int j=0;j<n;++j){
                if((mask&(1<<j))) continue;
                int nmask = (mask|(1<<j));
                if(mat[i][j]) dp[nmask][j] = max(dp[nmask][j],dp[mask][i]+1);
                dp[nmask][i] = max(dp[nmask][i],dp[mask][i]);
            }
            ans = max(ans,dp[mask][i]);
        }
    }
    cout<<n-ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}