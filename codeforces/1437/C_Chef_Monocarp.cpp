#include<bits/stdc++.h>
using namespace std;
#define int long long
int n;
const int inf = (int)1e9;
vector<int> a;  
int dp[401][201];
int f(int t=1,int idx = 0){
    if(idx==n) return 0;
    if(t>(2*n)) return inf;
    int &ans = dp[t][idx];
    if(ans!=-1) return ans;
    return ans = min(f(t+1,idx),llabs(a[idx]-t)+f(t+1,idx+1));
};
void solve(){
    cin>>n;
    a.resize(n);
    memset(dp,-1,sizeof(dp));
    for(auto& it: a) cin>>it;
    sort(begin(a),end(a));
    cout<<f()<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}