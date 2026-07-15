#include<bits/stdc++.h>
using namespace std;

int main(){
    int t; cin>> t;
    while(t--){
        int n; cin>>n;
        string s; cin>>s;
        int len = 0;
        for(int i=0;i<n;++i){
            if(s[i]=='*') continue;
            int j = i;
            while(j<n and s[j]=='#') j++;
            len = max(len,j-i);
            i = j-1;
        }

        cout<<(len+1)/2<<'\n';
    }
}
