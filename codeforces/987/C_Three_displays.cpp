#include<bits/stdc++.h>
using namespace std;
// #define int long long
const int INF = 1e9;
int n; 
vector<int> s,c;
int dp[3001][3002][4]; // idx,prevguy and how many we have taken till now

int f(int idx = 0,int prev =3001,int taken = 0){
    if(idx == n){
        if(taken==3) return 0;
        else return INF;
    }
    int &ans = dp[idx][prev][taken];
    if(ans!=-1) return ans;
    ans = f(idx+1,prev,taken);
    if(taken==0 or (taken==1 and s[prev]<s[idx]) or (taken==2 and s[prev]<s[idx])){
        ans = min(ans,c[idx]+f(idx+1,idx,taken+1));
    }
    return ans;
}

void solve(){
    cin>>n;
    s.resize(n);
    c.resize(n);
    for(auto& it: s) cin>>it;
    for(auto& it: c) cin>>it;
    memset(dp,-1,sizeof(dp));
    int ans =f();
    cout<<((ans==INF)?-1:ans)<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}