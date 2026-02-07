#include <bits/stdc++.h>
using namespace std;
#define int long long
int dp[101][101][12];
char par[101][101][12];
void solve(){
    int n,m,k; cin>>n>>m>>k;
    const int mod =k+1;
    vector<string> grid(n);
    for(auto& it: grid) cin>>it;
    memset(dp,-1,sizeof dp);
    for(int i=0;i<m;++i){
        int val = grid[n-1][i]-'0';
        dp[n-1][i][val%mod] = val;
    }
    for(int i=n-2;i>=0;--i){
        for(int j=0;j<m;++j){
            int val = grid[i][j]-'0';
            for(int rem=0;rem<mod;++rem){
                int prev = (rem-(val%mod)+mod)%mod;
                if(j+1<m and dp[i+1][j+1][prev]!=-1){
                    int ns =dp[i+1][j+1][prev]+val;
                    if(ns>dp[i][j][rem]){
                        dp[i][j][rem] = ns;
                        par[i][j][rem] ='L';
                    }
                }
                if(j-1>=0 and dp[i+1][j-1][prev]!=-1){
                    int ns = dp[i+1][j-1][prev]+val;
                    if(ns>dp[i][j][rem]){
                        dp[i][j][rem] = ns;
                        par[i][j][rem] = 'R';
                    }
                }
            }
        }
    }
    int ans = -1,cy =-1;
    for(int i=0;i<m;++i){
        if(dp[0][i][0]>ans){
            ans = dp[0][i][0];
            cy = i;
        }
    }
    if(ans==-1){
        cout<<-1<<endl;
        return ;
    }
    string res = "";
    int crem=0;
    for(int i=0;i<n-1;++i){
        char curr = par[i][cy][crem];
        res+=curr;
        int val = grid[i][cy]-'0';
        crem = (crem-(val%mod)+mod)%mod;
        if(curr=='L') cy++;
        else cy--;
    }
    reverse(begin(res),end(res));
    cout<<ans<<endl<<cy+1<<endl<<res<<endl;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    // cin >> t;
    while(t--) solve();
    return 0;
}