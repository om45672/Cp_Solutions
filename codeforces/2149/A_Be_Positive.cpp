#include<bits/stdc++.h>
using namespace std;

signed main(){
    int t; cin>>t;
    while(t--){
        int n; cin>>n;
        int ans = 0;
        int m = 0;
        for(int i=0;i<n;++i){
            int x; cin>>x;
            if(x==-1) m++;
            if(x==0) ans++;
        }
        if(m&1) ans+=2;
        cout<<ans<<endl;
    }
    return 0;
}