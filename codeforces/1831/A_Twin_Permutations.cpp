#include<bits/stdc++.h>
using namespace std;

signed main(){
    int _; cin>>_;
    while(_-->0){
        int n; cin>>n;
        for(int i=0,x;i<n and cin>>x;++i){
            cout<<n-x+1<<" ";
        }
        cout<<endl;
    }
}