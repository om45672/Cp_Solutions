#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9+7;

int power(int a,int b){
    int r = 1;
    while(b){
        if(b&1) r = r*a%MOD;
        a = a*a%MOD;
        b>>=1;
    }
    return r;
}
const int BIT = 20;
const int MAXN = 1<<20;
int dp[MAXN];

void solve(){
    int n; cin>>n;
    for(int i=0;i<n;++i){
        int x; cin>>x;
        dp[x]++;
    }
    for(int b=0;b<BIT;++b){
        for(int mask = 0; mask<MAXN;++mask){
            if((mask&(1<<b)) == 0) dp[mask]+=dp[mask|(1<<b)];
        }
    }
    int ans = 0;
    for(int mask =0;mask<MAXN;++mask){
        int ways = (power(2,dp[mask])-1+MOD)%MOD;
        if(__builtin_popcountll(mask)&1) ans = ((ans-ways)%MOD+MOD)%MOD;
        else ans = (ans+ways)%MOD;
    }
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}