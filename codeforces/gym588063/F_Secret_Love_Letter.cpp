#include<bits/stdc++.h>
using namespace std;

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        string R;
        cin>>R;
        string M;
        cin>>M;
        int i=0;
        int j=n-1;
        int numberofflips = 0;
        while(i<j){
            if(R[i]==R[j]){
                i++;
                j--;
            }
            else{
                if(R[i]=='1') R[j]='1';
                else R[i] = '1';
                numberofflips++;
                i++;
                j--;
            }
        }
        string ans="";
        for(int i=0;i<n;i++){
            if(R[i]=='0' && M[i]=='0') ans+="0";
            else if(R[i]=='1' && M[i]=='1') ans+="0";
            else ans+="1";
        }
        cout<<numberofflips<<endl;
        cout<<ans<<endl;
    }
    return 0;
}