#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;
void Mul(int& a,int b){
    a = a*b%mod;
}
void Add(int& a,int b){
    a =  ((a+b)%mod+mod)%mod;
}
void solve(){
    int n; cin>>n;
    vector<int> dp(n+1),ndp,pref;
    for(int i=1;i<=n;++i) dp[i] = 1;
    for(int prev=n-1;prev>0;--prev){
        ndp.assign(n+1,0);
        pref = dp;
        for(int i=1;i<=n;++i) Add(pref[i],pref[i-1]);
        for(int i=1;i<=n;++i) Add(ndp[i],pref[min(n,i+1)]);
        dp.swap(ndp);
    }
    int ans = 0;
    for(int i=1;i<=n;++i) Add(ans,dp[i]);
    cout<<ans<<'\n';
}

signed main(){
    cin.tie(0)->sync_with_stdio(0);
    int t; cin>>t;
    while(t--) solve();
    return 0;
}