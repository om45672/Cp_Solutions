#include<bits/stdc++.h>
using namespace std;

signed main(){
    int t;
    cin>>t;
    while(t--){
        string s;
        cin>>s;
        int n = s.length();
        bool cnt = false;
        for(int i=0;i<n-1;i++){
            if(s[i]==s[i+1]){
                cnt = true;
                break;
            }
        }
        if(cnt == true) cout<<1<<endl;
        else cout<<s.length()<<endl;
    }
    return 0;
}