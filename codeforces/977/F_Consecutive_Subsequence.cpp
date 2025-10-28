#include<bits/stdc++.h>
using namespace std;
#define int long long
int n;
vector<int> a;

void solve(){
    cin>>n;
    a.resize(n);
    for(auto& it: a) cin>>it;
    vector<int> dp(n+1,1); 
    map<int,int> last;
    int maxi = 1,idx=0;
    for(int i=0;i<n;++i){
        if(last.count(a[i]-1)){
            int prev = last[a[i]-1];
            dp[i] =1+dp[prev];
        }
        last[a[i]] = i;
        if(dp[i]>maxi){
            maxi = dp[i];
            idx = i;
        }
    }
    cout<<maxi<<endl;
    vector<int> ans;
    int val = a[idx];
    for(int i=idx;i>=0;--i){
        if(a[i]==val and dp[i]==maxi){
            ans.push_back(i+1);
            val--;
            maxi--;
        }
    }
    reverse(begin(ans),end(ans));
    for(auto& it: ans) cout<<it<<" "; cout<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}