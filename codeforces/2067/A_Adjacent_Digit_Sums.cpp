#include<bits/stdc++.h>
using namespace std;

bool poss(int x, int y){
    if(x==y) return false;
    if(y-x==1) return true;
    if((x-y-8>=0)&&(x-y-8)%9==0) return true;
    return false;
}

signed main(){
    int t;
    cin>>t;
    while(t--){
        int x,y;
        cin>>x>>y;
        if(poss(x,y)) cout<<"YES";
        else cout<<"NO";
        cout<<endl;
    }
    return 0;
}