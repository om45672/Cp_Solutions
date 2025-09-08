#include<bits/stdc++.h>
using namespace std;
#define int long long
void solve(){
    int n; cin>>n;
    int maxi = 1;
    for(int i=1;i<=30;++i){
        int s = i;
        while(n%s==0) s++;
        maxi = max(maxi,s-i);
    }
    cout<<maxi<<endl;
}

signed main(){
    int t; cin>>t;
    while(t--) solve();
    return 0;
}