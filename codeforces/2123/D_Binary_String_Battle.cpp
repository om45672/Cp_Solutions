#include<bits/stdc++.h>
using namespace std;

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t; cin>>t;
    while(t--){
        int n,k;
        cin>>n>>k;
        string s;
        cin>>s;
        int one =0;
        for(int i=0;i<n;++i) one+=(s[i]=='1');
        if(one<=k || (n<(2*k))){
            cout<<"Alice"<<endl;
        }
        else cout<<"Bob"<<endl;
    }
}