#include<bits/stdc++.h>
using namespace std;

signed main(){
    int t;
    cin>>t;
    while(t--){
        string s;
        cin>>s;
        int n = s.length();
        string ans = "";
        for(int i=0;i<n-2;i++){
            ans+=s[i];
        }
        ans+="i";
        cout<<ans<<endl;
    }
    return 0;
}