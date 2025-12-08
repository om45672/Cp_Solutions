#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,m;
int dp[22][1001];
const int MOD = 1e9+7;
int f(int idx=0,int prev=1){
    if(idx==2*m) return 1;
    int &ans = dp[idx][prev];
    if(ans!=-1) return ans;
    ans = 0;
    for(int i=prev;i<=n;++i){
        ans = (ans+f(idx+1,i))%MOD;
    }
    return ans;
};

void solve(){
    cin>>n>>m;
    memset(dp,-1,sizeof(dp));
    cout<<f()<<endl;    
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}