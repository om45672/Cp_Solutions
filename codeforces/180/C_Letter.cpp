#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    string s; cin>>s;
    int n = s.size();
    int total = 0;
    for(auto& it: s) total+=(it>='A' and it<='Z');
    int ans = total;
    int curr = 0;
    for(int i=0;i<n;++i){
        curr+=(s[i]>='A' and s[i]<='Z');
        int cost = (i+1-curr)+(total-curr);
        ans = min(ans,cost);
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