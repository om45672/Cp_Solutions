#include<bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin>>t;
    while(t--){
        int x;
        cin>>x;
        int v = log2(x);
        cout<<v*2+3<<endl;
    }
    return 0;
}