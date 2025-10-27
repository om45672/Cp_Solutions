#include<bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e18;
int n;
vector<int> t;
void solve(){
     cin>>n;
    t.resize(n);
    for(auto& it: t) cin>>it;
    vector<int> dp(n+1,INF);
    dp[0] = 0;
    for(int i=0;i<n;++i){
        int single = 20+dp[i];
        auto idx = lower_bound(begin(t),end(t),t[i]-89)-begin(t);
        int ninety = 50+dp[idx];
        auto iidx = lower_bound(begin(t),end(t),t[i]-1439)-begin(t);
        int day = 120+dp[iidx];
        dp[i+1] = min({single,ninety,day});
        cout<<dp[i+1]-dp[i]<<endl;
    }
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}